package com.aegisgaze.crypto

import java.security.SecureRandom
import javax.crypto.Cipher
import javax.crypto.KeyGenerator
import javax.crypto.SecretKey
import javax.crypto.spec.GCMParameterSpec
import javax.crypto.spec.SecretKeySpec

/**
 * AES-256-GCM cryptographic engine for local message encryption.
 *
 * Payload format: [12-byte IV] + [Ciphertext + GCM Auth Tag]
 * Auth tag length: 128 bits
 */
object CryptoEngine {

    private const val ALGORITHM = "AES"
    private const val TRANSFORMATION = "AES/GCM/NoPadding"
    private const val IV_LENGTH_BYTES = 12
    private const val TAG_LENGTH_BITS = 128
    private const val KEY_SIZE_BITS = 256

    private val secureRandom = SecureRandom()

    /**
     * Generates a new AES-256 secret key.
     */
    fun generateKey(): SecretKey {
        val keyGenerator = KeyGenerator.getInstance(ALGORITHM)
        keyGenerator.init(KEY_SIZE_BITS, secureRandom)
        return keyGenerator.generateKey()
    }

    /**
     * Reconstructs a SecretKey from raw bytes.
     */
    fun keyFromBytes(rawKey: ByteArray): SecretKey {
        require(rawKey.size == KEY_SIZE_BITS / 8) {
            "Key must be exactly ${KEY_SIZE_BITS / 8} bytes"
        }
        return SecretKeySpec(rawKey, ALGORITHM)
    }

    /**
     * Encrypts plaintext bytes using AES-256-GCM.
     *
     * @param plaintext Raw bytes to encrypt
     * @param key AES-256 secret key
     * @return Combined payload: [12-byte IV] + [Ciphertext with appended auth tag]
     */
    fun encrypt(plaintext: ByteArray, key: SecretKey): ByteArray {
        val iv = ByteArray(IV_LENGTH_BYTES).also { secureRandom.nextBytes(it) }

        val cipher = Cipher.getInstance(TRANSFORMATION)
        val gcmSpec = GCMParameterSpec(TAG_LENGTH_BITS, iv)
        cipher.init(Cipher.ENCRYPT_MODE, key, gcmSpec)

        val ciphertext = cipher.doFinal(plaintext)

        // Concatenate: [IV] + [Ciphertext + Auth Tag]
        return iv + ciphertext
    }

    /**
     * Decrypts a combined payload produced by [encrypt].
     *
     * @param payload Combined byte array: [12-byte IV] + [Ciphertext with auth tag]
     * @param key AES-256 secret key (must match the key used for encryption)
     * @return Decrypted plaintext bytes
     * @throws javax.crypto.AEADBadTagException if authentication fails (tampered data)
     */
    fun decrypt(payload: ByteArray, key: SecretKey): ByteArray {
        require(payload.size > IV_LENGTH_BYTES) {
            "Payload too short to contain IV and ciphertext"
        }

        val iv = payload.copyOfRange(0, IV_LENGTH_BYTES)
        val ciphertext = payload.copyOfRange(IV_LENGTH_BYTES, payload.size)

        val cipher = Cipher.getInstance(TRANSFORMATION)
        val gcmSpec = GCMParameterSpec(TAG_LENGTH_BITS, iv)
        cipher.init(Cipher.DECRYPT_MODE, key, gcmSpec)

        return cipher.doFinal(ciphertext)
    }

    /**
     * Convenience: encrypt a UTF-8 string message.
     */
    fun encryptMessage(message: String, key: SecretKey): ByteArray {
        return encrypt(message.toByteArray(Charsets.UTF_8), key)
    }

    /**
     * Convenience: decrypt payload back to a UTF-8 string.
     */
    fun decryptMessage(payload: ByteArray, key: SecretKey): String {
        return decrypt(payload, key).toString(Charsets.UTF_8)
    }
}
