package com.aegisgaze.ui

import androidx.compose.animation.core.animateDpAsState
import androidx.compose.animation.core.tween
import androidx.compose.foundation.background
import androidx.compose.foundation.layout.Arrangement
import androidx.compose.foundation.layout.Box
import androidx.compose.foundation.layout.Column
import androidx.compose.foundation.layout.Row
import androidx.compose.foundation.layout.Spacer
import androidx.compose.foundation.layout.fillMaxSize
import androidx.compose.foundation.layout.fillMaxWidth
import androidx.compose.foundation.layout.height
import androidx.compose.foundation.layout.padding
import androidx.compose.foundation.layout.size
import androidx.compose.foundation.layout.width
import androidx.compose.foundation.lazy.LazyColumn
import androidx.compose.foundation.lazy.items
import androidx.compose.foundation.lazy.rememberLazyListState
import androidx.compose.foundation.shape.CircleShape
import androidx.compose.foundation.shape.RoundedCornerShape
import androidx.compose.material.icons.Icons
import androidx.compose.material.icons.automirrored.filled.ArrowBack
import androidx.compose.material3.Card
import androidx.compose.material3.CardDefaults
import androidx.compose.material3.ExperimentalMaterial3Api
import androidx.compose.material3.Icon
import androidx.compose.material3.IconButton
import androidx.compose.material3.MaterialTheme
import androidx.compose.material3.OutlinedTextField
import androidx.compose.material3.Surface
import androidx.compose.material3.Text
import androidx.compose.material3.TopAppBar
import androidx.compose.material3.TopAppBarDefaults
import androidx.compose.runtime.Composable
import androidx.compose.runtime.LaunchedEffect
import androidx.compose.runtime.collectAsState
import androidx.compose.runtime.getValue
import androidx.compose.runtime.mutableStateOf
import androidx.compose.runtime.remember
import androidx.compose.runtime.setValue
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.draw.blur
import androidx.compose.ui.draw.clip
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.text.font.FontWeight
import androidx.compose.ui.text.style.TextAlign
import androidx.compose.ui.unit.Dp
import androidx.compose.ui.unit.dp
import androidx.compose.ui.unit.sp
import com.aegisgaze.biometric.BiometricGuard
import com.aegisgaze.data.ContactEntity
import com.aegisgaze.ui.screens.AddContactScreen
import com.aegisgaze.ui.screens.ContactListScreen
import com.aegisgaze.ui.screens.SettingsScreen
import kotlinx.coroutines.flow.StateFlow

/**
 * Root composable with navigation and biometric blur overlay.
 */
@Composable
fun AegisGazeApp(
    viewModel: AegisGazeViewModel
) {
    val isSafe by viewModel.isSystemSafe.collectAsState()
    val state by viewModel.securityState.collectAsState()
    val contacts by viewModel.contacts.collectAsState()
    val messages by viewModel.currentMessages.collectAsState()

    var currentScreen by remember { mutableStateOf<AppScreen>(AppScreen.Contacts) }

    val blurRadius: Dp by animateDpAsState(
        targetValue = if (isSafe) 0.dp else 45.dp,
        animationSpec = tween(durationMillis = 150),
        label = "blur_animation"
    )

    Surface(
        modifier = Modifier.fillMaxSize(),
        color = MaterialTheme.colorScheme.background
    ) {
        Box(modifier = Modifier.fillMaxSize()) {
            // Main content (blurred when unsafe)
            Box(modifier = Modifier.fillMaxSize().blur(blurRadius)) {
                when (currentScreen) {
                    is AppScreen.Contacts -> {
                        ContactListScreen(
                            contacts = contacts,
                            onContactClick = { contactId ->
                                viewModel.setCurrentContact(contactId)
                                currentScreen = AppScreen.Chat(contactId)
                            },
                            onAddContact = { currentScreen = AppScreen.AddContact },
                            onSettingsClick = { currentScreen = AppScreen.Settings }
                        )
                    }
                    is AppScreen.Chat -> {
                        ChatScreen(
                            contactName = viewModel.getCurrentContactName(),
                            messages = messages,
                            onSendMessage = { viewModel.sendMessage(it) },
                            onBack = { currentScreen = AppScreen.Contacts }
                        )
                    }
                    is AppScreen.AddContact -> {
                        AddContactScreen(
                            onBack = { currentScreen = AppScreen.Contacts },
                            onAddContact = { name ->
                                viewModel.addContact(name)
                                currentScreen = AppScreen.Contacts
                            }
                        )
                    }
                    is AppScreen.Settings -> {
                        SettingsScreen(onBack = { currentScreen = AppScreen.Contacts })
                    }
                }
            }

            // Security overlay when unsafe
            if (!isSafe) {
                SecurityOverlay(state = state)
            }
        }
    }
}

sealed class AppScreen {
    object Contacts : AppScreen()
    data class Chat(val contactId: String) : AppScreen()
    object AddContact : AppScreen()
    object Settings : AppScreen()
}

@OptIn(ExperimentalMaterial3Api::class)
@Composable
private fun ChatScreen(
    contactName: String,
    messages: List<ChatMessage>,
    onSendMessage: (String) -> Unit,
    onBack: () -> Unit
) {
    Column(modifier = Modifier.fillMaxSize().background(Color(0xFF0F0F23))) {
        TopAppBar(
            title = {
                Row(verticalAlignment = Alignment.CenterVertically) {
                    Box(
                        modifier = Modifier
                            .size(36.dp)
                            .clip(CircleShape)
                            .background(Color(0xFF0F3460)),
                        contentAlignment = Alignment.Center
                    ) {
                        Text(
                            text = contactName.firstOrNull()?.uppercase() ?: "?",
                            color = Color.White,
                            fontWeight = FontWeight.Bold
                        )
                    }
                    Spacer(modifier = Modifier.width(12.dp))
                    Column {
                        Text(text = contactName, fontSize = 16.sp, fontWeight = FontWeight.Medium)
                        Text(
                            text = "E2E Encrypted",
                            fontSize = 11.sp,
                            color = Color(0xFF00E676)
                        )
                    }
                }
            },
            navigationIcon = {
                IconButton(onClick = onBack) {
                    Icon(Icons.AutoMirrored.Filled.ArrowBack, "Back", tint = Color.White)
                }
            },
            colors = TopAppBarDefaults.topAppBarColors(
                containerColor = Color(0xFF1A1A2E),
                titleContentColor = Color.White
            )
        )

        ChatMessageList(messages = messages, modifier = Modifier.weight(1f))
        MessageInput(onSendMessage = onSendMessage)
    }
}

@Composable
private fun ChatMessageList(
    messages: List<ChatMessage>,
    modifier: Modifier = Modifier
) {
    val listState = rememberLazyListState()

    LaunchedEffect(messages.size) {
        if (messages.isNotEmpty()) {
            listState.animateScrollToItem(messages.size - 1)
        }
    }

    if (messages.isEmpty()) {
        Box(
            modifier = modifier
                .fillMaxWidth()
                .background(Color(0xFF16213E)),
            contentAlignment = Alignment.Center
        ) {
            Column(horizontalAlignment = Alignment.CenterHorizontally) {
                Text(text = "No messages yet", color = Color.Gray, fontSize = 14.sp)
                Spacer(modifier = Modifier.height(4.dp))
                Text(
                    text = "Messages are encrypted with AES-256-GCM",
                    color = Color(0xFF00E676),
                    fontSize = 12.sp
                )
            }
        }
    } else {
        LazyColumn(
            state = listState,
            modifier = modifier
                .fillMaxWidth()
                .background(Color(0xFF16213E))
                .padding(horizontal = 12.dp, vertical = 8.dp),
            verticalArrangement = Arrangement.spacedBy(8.dp)
        ) {
            items(messages) { message ->
                MessageBubble(message = message)
            }
        }
    }
}

@Composable
private fun MessageBubble(message: ChatMessage) {
    val isOutgoing = message.isOutgoing
    val alignment = if (isOutgoing) Alignment.End else Alignment.Start
    val bubbleColor = if (isOutgoing) Color(0xFF0F3460) else Color(0xFF1A1A2E)

    Column(
        modifier = Modifier.fillMaxWidth(),
        horizontalAlignment = alignment
    ) {
        Card(
            shape = RoundedCornerShape(
                topStart = 12.dp,
                topEnd = 12.dp,
                bottomStart = if (isOutgoing) 12.dp else 2.dp,
                bottomEnd = if (isOutgoing) 2.dp else 12.dp
            ),
            colors = CardDefaults.cardColors(containerColor = bubbleColor)
        ) {
            Text(
                text = message.content,
                modifier = Modifier.padding(horizontal = 14.dp, vertical = 10.dp),
                color = Color.White,
                fontSize = 15.sp
            )
        }
        Text(
            text = message.timestamp,
            fontSize = 11.sp,
            color = Color.Gray,
            modifier = Modifier.padding(top = 2.dp, start = 4.dp, end = 4.dp)
        )
    }
}

@Composable
private fun MessageInput(onSendMessage: (String) -> Unit) {
    var text by remember { mutableStateOf("") }

    Row(
        modifier = Modifier
            .fillMaxWidth()
            .background(Color(0xFF1A1A2E))
            .padding(horizontal = 12.dp, vertical = 8.dp),
        verticalAlignment = Alignment.CenterVertically
    ) {
        OutlinedTextField(
            value = text,
            onValueChange = { text = it },
            modifier = Modifier.weight(1f),
            placeholder = { Text("Type a secure message...", color = Color.Gray) },
            shape = RoundedCornerShape(24.dp),
            singleLine = true
        )

        Spacer(modifier = Modifier.width(8.dp))

        IconButton(
            onClick = {
                if (text.isNotBlank()) {
                    onSendMessage(text.trim())
                    text = ""
                }
            }
        ) {
            Text("Send", color = Color(0xFF00E676), fontWeight = FontWeight.Bold)
        }
    }
}

@Composable
private fun SecurityOverlay(state: BiometricGuard.SecurityState) {
    Box(
        modifier = Modifier
            .fillMaxSize()
            .background(Color(0xCC000000)),
        contentAlignment = Alignment.Center
    ) {
        Column(
            horizontalAlignment = Alignment.CenterHorizontally,
            modifier = Modifier.padding(32.dp)
        ) {
            Text(text = "\uD83D\uDEE1\uFE0F", fontSize = 64.sp)
            Spacer(modifier = Modifier.height(16.dp))
            Text(
                text = "SCREEN OBFUSCATED",
                color = Color(0xFFFF5252),
                fontSize = 22.sp,
                fontWeight = FontWeight.Bold,
                textAlign = TextAlign.Center
            )
            Spacer(modifier = Modifier.height(12.dp))
            Text(
                text = getSecurityMessage(state),
                color = Color(0xFFBDBDBD),
                fontSize = 14.sp,
                textAlign = TextAlign.Center,
                lineHeight = 20.sp
            )
        }
    }
}

private fun getSecurityMessage(state: BiometricGuard.SecurityState): String {
    return when (state) {
        BiometricGuard.SecurityState.LOCKED ->
            "No registered eye path detected.\nPosition your face in front of the camera."
        BiometricGuard.SecurityState.INTRUDER ->
            "Multiple lookers detected.\nScreen secured against shoulder surfing."
        BiometricGuard.SecurityState.LOOKED_AWAY ->
            "Unregistered eye path detected.\nLook directly at the screen to unlock."
        BiometricGuard.SecurityState.SAFE -> ""
    }
}

data class ChatMessage(
    val id: Long,
    val content: String,
    val timestamp: String,
    val isOutgoing: Boolean
)
