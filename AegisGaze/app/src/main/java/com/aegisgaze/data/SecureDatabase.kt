package com.aegisgaze.data

import android.content.Context
import android.security.keystore.KeyGenParameterSpec
import android.security.keystore.KeyProperties
import net.sqlcipher.database.SupportFactory
import java.security.KeyStore
import java.security.SecureRandom
import javax.crypto.Cipher
import javax.crypto.KeyGenerator
import javax.crypto.SecretKey
import javax.crypto.spec.GCMParameterSpec

/**
 * Secure database factory using SQLCipher with a passphrase protected
 * by Android's hardware-backed Keystore (TEE).
 *
 * Strategy: Generate a random 32-byte passphrase on first use, then
 * encrypt it with an AES-256-GCM key stored in the Android Keystore.
 * The encrypted passphrase is persisted in SharedPreferences. On
 * subsequent launches, the Keystore key decrypts the passphrase for
 * SQLCipher. The raw passphrase never touches disk unencrypted.
 */
object SecureDatabase {

    private const val KEYSTORE_ALIAS = "aegisgaze_db_key"
    private const val ANDROID_KEYSTORE = "AndroidKeyStore"
    private const val PREFS_NAME = "aegisgaze_secure_prefs"
    private const val PREF_ENCRYPTED_PASSPHRASE = "encrypted_db_passphrase"
    private const val IV_LENGTH = 12
    private const val TAG_LENGTH_BITS = 128
    private const val PASSPHRASE_LENGTH = 32

    fun getSupportFactory(context: Context): SupportFactory {
        val passphrase = getOrCreatePassphrase(context)
        return SupportFactory(passphrase)
    }

    private fun getOrCreatePassphrase(context: Context): ByteArray {
        val prefs = context.getSharedPreferences(PREFS_NAME, Context.MODE_PRIVATE)
        val stored = prefs.getString(PREF_ENCRYPTED_PASSPHRASE, null)

        return if (stored != null) {
            decryptPassphrase(android.util.Base64.decode(stored, android.util.Base64.NO_WRAP))
        } else {
            val passphrase = generateRandomPassphrase()
            val encrypted = encryptPassphrase(passphrase)
            prefs.edit()
                .putString(
                    PREF_ENCRYPTED_PASSPHRASE,
                    android.util.Base64.encodeToString(encrypted, android.util.Base64.NO_WRAP)
                )
                .apply()
            passphrase
        }
    }

    private fun generateRandomPassphrase(): ByteArray {
        return ByteArray(PASSPHRASE_LENGTH).also { SecureRandom().nextBytes(it) }
    }

    private fun encryptPassphrase(passphrase: ByteArray): ByteArray {
        val key = getOrCreateKeystoreKey()
        val cipher = Cipher.getInstance("AES/GCM/NoPadding")
        cipher.init(Cipher.ENCRYPT_MODE, key)
        val iv = cipher.iv
        val ciphertext = cipher.doFinal(passphrase)
        // Store as [IV_LENGTH][IV][ciphertext+tag]
        return byteArrayOf(iv.size.toByte()) + iv + ciphertext
    }

    private fun decryptPassphrase(blob: ByteArray): ByteArray {
        val key = getOrCreateKeystoreKey()
        val ivLength = blob[0].toInt() and 0xFF
        val iv = blob.copyOfRange(1, 1 + ivLength)
        val ciphertext = blob.copyOfRange(1 + ivLength, blob.size)

        val cipher = Cipher.getInstance("AES/GCM/NoPadding")
        val spec = GCMParameterSpec(TAG_LENGTH_BITS, iv)
        cipher.init(Cipher.DECRYPT_MODE, key, spec)
        return cipher.doFinal(ciphertext)
    }

    private fun getOrCreateKeystoreKey(): SecretKey {
        val keyStore = KeyStore.getInstance(ANDROID_KEYSTORE)
        keyStore.load(null)

        keyStore.getKey(KEYSTORE_ALIAS, null)?.let {
            return it as SecretKey
        }

        val keyGenerator = KeyGenerator.getInstance(
            KeyProperties.KEY_ALGORITHM_AES,
            ANDROID_KEYSTORE
        )

        val spec = KeyGenParameterSpec.Builder(
            KEYSTORE_ALIAS,
            KeyProperties.PURPOSE_ENCRYPT or KeyProperties.PURPOSE_DECRYPT
        )
            .setBlockModes(KeyProperties.BLOCK_MODE_GCM)
            .setEncryptionPaddings(KeyProperties.ENCRYPTION_PADDING_NONE)
            .setKeySize(256)
            .setUserAuthenticationRequired(false)
            .build()

        keyGenerator.init(spec)
        return keyGenerator.generateKey()
    }
}
