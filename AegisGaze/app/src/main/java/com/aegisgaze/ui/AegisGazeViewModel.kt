package com.aegisgaze.ui

import android.app.Application
import androidx.lifecycle.AndroidViewModel
import androidx.lifecycle.viewModelScope
import com.aegisgaze.biometric.BiometricGuard
import com.aegisgaze.crypto.CryptoEngine
import com.aegisgaze.data.AppDatabase
import com.aegisgaze.data.ContactEntity
import com.aegisgaze.data.MessageEntity
import kotlinx.coroutines.flow.MutableStateFlow
import kotlinx.coroutines.flow.SharingStarted
import kotlinx.coroutines.flow.StateFlow
import kotlinx.coroutines.flow.asStateFlow
import kotlinx.coroutines.ExperimentalCoroutinesApi
import kotlinx.coroutines.flow.flatMapLatest
import kotlinx.coroutines.flow.flowOf
import kotlinx.coroutines.flow.map
import kotlinx.coroutines.flow.stateIn
import kotlinx.coroutines.launch
import java.util.UUID

@OptIn(ExperimentalCoroutinesApi::class)
class AegisGazeViewModel(application: Application) : AndroidViewModel(application) {

    val biometricGuard = BiometricGuard()

    private val database = AppDatabase.getInstance(application)
    private val messageDao = database.messageDao()
    private val contactDao = database.contactDao()

    val isSystemSafe: StateFlow<Boolean> = biometricGuard.isSystemSafe
    val securityState: StateFlow<BiometricGuard.SecurityState> = biometricGuard.securityState

    val contacts: StateFlow<List<ContactEntity>> = contactDao.getAllContacts()
        .stateIn(viewModelScope, SharingStarted.Lazily, emptyList())

    private val _currentContactId = MutableStateFlow<String?>(null)
    val currentContactId: StateFlow<String?> = _currentContactId.asStateFlow()

    val currentMessages: StateFlow<List<ChatMessage>> = _currentContactId
        .flatMapLatest { contactId ->
            if (contactId == null) flowOf(emptyList())
            else messageDao.getMessagesForContact(contactId).map { entities ->
                entities.map { entity ->
                    val contact = contactDao.getContact(contactId)
                    val key = contact?.let { CryptoEngine.keyFromBytes(it.sharedKey) }
                    val decrypted = if (key != null) {
                        try {
                            CryptoEngine.decryptMessage(entity.encryptedContent, key)
                        } catch (e: Exception) {
                            "[Decryption failed]"
                        }
                    } else "[Key unavailable]"

                    ChatMessage(
                        id = entity.id,
                        content = decrypted,
                        timestamp = formatTimestamp(entity.timestamp),
                        isOutgoing = entity.isOutgoing
                    )
                }
            }
        }
        .stateIn(viewModelScope, SharingStarted.Lazily, emptyList())

    fun setCurrentContact(contactId: String) {
        _currentContactId.value = contactId
    }

    fun sendMessage(content: String) {
        val contactId = _currentContactId.value ?: return
        viewModelScope.launch {
            val contact = contactDao.getContact(contactId) ?: return@launch
            val key = CryptoEngine.keyFromBytes(contact.sharedKey)
            val encrypted = CryptoEngine.encryptMessage(content, key)

            messageDao.insertMessage(
                MessageEntity(
                    contactId = contactId,
                    encryptedContent = encrypted,
                    timestamp = System.currentTimeMillis(),
                    isOutgoing = true
                )
            )
        }
    }

    fun addContact(name: String) {
        viewModelScope.launch {
            val key = CryptoEngine.generateKey()
            val contact = ContactEntity(
                id = UUID.randomUUID().toString(),
                displayName = name,
                sharedKey = key.encoded
            )
            contactDao.insertContact(contact)
        }
    }

    fun getCurrentContactName(): String {
        val contactId = _currentContactId.value ?: return ""
        return contacts.value.find { it.id == contactId }?.displayName ?: ""
    }

    private fun formatTimestamp(millis: Long): String {
        val sdf = java.text.SimpleDateFormat("HH:mm", java.util.Locale.getDefault())
        return sdf.format(java.util.Date(millis))
    }

    override fun onCleared() {
        super.onCleared()
        biometricGuard.release()
    }
}
