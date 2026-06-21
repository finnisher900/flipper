package com.aegisgaze.ui

import androidx.lifecycle.ViewModel
import com.aegisgaze.biometric.BiometricGuard
import com.aegisgaze.data.MessageRepository
import kotlinx.coroutines.flow.StateFlow

class AegisGazeViewModel : ViewModel() {

    val biometricGuard = BiometricGuard()
    private val messageRepository = MessageRepository()

    val isSystemSafe: StateFlow<Boolean> = biometricGuard.isSystemSafe
    val securityState: StateFlow<BiometricGuard.SecurityState> = biometricGuard.securityState
    val messages: StateFlow<List<ChatMessage>> = messageRepository.messages

    fun sendMessage(content: String) {
        messageRepository.addMessage(content, isOutgoing = true)
    }

    override fun onCleared() {
        super.onCleared()
        biometricGuard.release()
    }
}
