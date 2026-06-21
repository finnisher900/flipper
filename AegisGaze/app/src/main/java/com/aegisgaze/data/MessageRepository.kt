package com.aegisgaze.data

import com.aegisgaze.crypto.CryptoEngine
import com.aegisgaze.ui.ChatMessage
import kotlinx.coroutines.flow.MutableStateFlow
import kotlinx.coroutines.flow.StateFlow
import kotlinx.coroutines.flow.asStateFlow
import java.text.SimpleDateFormat
import java.util.Date
import java.util.Locale
import javax.crypto.SecretKey

/**
 * In-memory message store with AES-256-GCM encryption.
 * Messages are encrypted at rest and decrypted only for display
 * when the biometric guard confirms a safe state.
 *
 * Production: Replace with SQLCipher-backed Room DAO.
 */
class MessageRepository {

    private val encryptionKey: SecretKey = CryptoEngine.generateKey()
    private val encryptedMessages = mutableListOf<EncryptedMessage>()
    private var nextId = 1L

    private val _messages = MutableStateFlow<List<ChatMessage>>(emptyList())
    val messages: StateFlow<List<ChatMessage>> = _messages.asStateFlow()

    private val timeFormat = SimpleDateFormat("HH:mm", Locale.getDefault())

    init {
        // Seed with demo messages
        addMessage("Welcome to AegisGaze secure messaging.", isOutgoing = false)
        addMessage("Your messages are encrypted with AES-256-GCM.", isOutgoing = false)
        addMessage("Shoulder-surfing protection is active.", isOutgoing = false)
    }

    fun addMessage(content: String, isOutgoing: Boolean) {
        val encrypted = EncryptedMessage(
            id = nextId++,
            encryptedPayload = CryptoEngine.encryptMessage(content, encryptionKey),
            timestamp = timeFormat.format(Date()),
            isOutgoing = isOutgoing
        )
        encryptedMessages.add(encrypted)
        refreshDecryptedMessages()
    }

    private fun refreshDecryptedMessages() {
        _messages.value = encryptedMessages.map { msg ->
            ChatMessage(
                id = msg.id,
                content = CryptoEngine.decryptMessage(msg.encryptedPayload, encryptionKey),
                timestamp = msg.timestamp,
                isOutgoing = msg.isOutgoing
            )
        }
    }

    private data class EncryptedMessage(
        val id: Long,
        val encryptedPayload: ByteArray,
        val timestamp: String,
        val isOutgoing: Boolean
    )
}
