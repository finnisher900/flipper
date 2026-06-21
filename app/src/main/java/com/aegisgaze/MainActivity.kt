package com.aegisgaze

import android.os.Bundle
import android.view.WindowManager
import androidx.activity.ComponentActivity
import androidx.activity.compose.setContent
import androidx.activity.viewModels
import androidx.compose.foundation.layout.Box
import androidx.compose.foundation.layout.Column
import androidx.compose.foundation.layout.Spacer
import androidx.compose.foundation.layout.fillMaxSize
import androidx.compose.foundation.layout.height
import androidx.compose.foundation.layout.padding
import androidx.compose.material3.Button
import androidx.compose.material3.MaterialTheme
import androidx.compose.material3.Surface
import androidx.compose.material3.Text
import androidx.compose.runtime.Composable
import androidx.compose.runtime.collectAsState
import androidx.compose.runtime.getValue
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.text.style.TextAlign
import androidx.compose.ui.unit.dp
import com.aegisgaze.biometric.CameraManager
import com.aegisgaze.ui.AegisGazeApp
import com.aegisgaze.ui.AegisGazeViewModel
import com.aegisgaze.ui.theme.AegisGazeTheme
import com.google.accompanist.permissions.ExperimentalPermissionsApi
import com.google.accompanist.permissions.isGranted
import com.google.accompanist.permissions.rememberPermissionState

class MainActivity : ComponentActivity() {

    private val viewModel: AegisGazeViewModel by viewModels()
    private lateinit var cameraManager: CameraManager

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)

        // Anti-leak: block screenshots, screen recording, task-switcher previews
        window.setFlags(
            WindowManager.LayoutParams.FLAG_SECURE,
            WindowManager.LayoutParams.FLAG_SECURE
        )

        cameraManager = CameraManager(this)

        setContent {
            AegisGazeTheme {
                AegisGazeScreen()
            }
        }
    }

    @OptIn(ExperimentalPermissionsApi::class)
    @Composable
    private fun AegisGazeScreen() {
        val cameraPermissionState = rememberPermissionState(android.Manifest.permission.CAMERA)

        if (cameraPermissionState.status.isGranted) {
            // Start camera analysis when permission is granted
            startBiometricGuard()

            val messages by viewModel.messages.collectAsState()

            AegisGazeApp(
                isSystemSafe = viewModel.isSystemSafe,
                securityState = viewModel.securityState,
                messages = messages,
                onSendMessage = { viewModel.sendMessage(it) }
            )
        } else {
            PermissionRequestScreen(
                onRequestPermission = { cameraPermissionState.launchPermissionRequest() }
            )
        }
    }

    @Composable
    private fun PermissionRequestScreen(onRequestPermission: () -> Unit) {
        Surface(
            modifier = Modifier.fillMaxSize(),
            color = MaterialTheme.colorScheme.background
        ) {
            Box(
                modifier = Modifier
                    .fillMaxSize()
                    .padding(32.dp),
                contentAlignment = Alignment.Center
            ) {
                Column(horizontalAlignment = Alignment.CenterHorizontally) {
                    Text(
                        text = "AegisGaze requires camera access for biometric shoulder-surfing defense.",
                        style = MaterialTheme.typography.bodyLarge,
                        textAlign = TextAlign.Center,
                        color = MaterialTheme.colorScheme.onBackground
                    )
                    Spacer(modifier = Modifier.height(24.dp))
                    Button(onClick = onRequestPermission) {
                        Text("Grant Camera Access")
                    }
                }
            }
        }
    }

    private fun startBiometricGuard() {
        cameraManager.startAnalysis(
            lifecycleOwner = this,
            analyzer = viewModel.biometricGuard
        )
    }

    override fun onDestroy() {
        super.onDestroy()
        cameraManager.shutdown()
    }
}
