package com.aegisgaze.biometric

import android.annotation.SuppressLint
import androidx.camera.core.ImageAnalysis
import androidx.camera.core.ImageProxy
import com.google.mlkit.vision.common.InputImage
import com.google.mlkit.vision.face.FaceDetection
import com.google.mlkit.vision.face.FaceDetector
import com.google.mlkit.vision.face.FaceDetectorOptions
import kotlinx.coroutines.flow.MutableStateFlow
import kotlinx.coroutines.flow.StateFlow
import kotlinx.coroutines.flow.asStateFlow

/**
 * Biometric guard that uses ML Kit Face Detection to determine
 * whether the screen is safe to display (single authorized viewer
 * with eyes open) or must be obfuscated.
 */
class BiometricGuard : ImageAnalysis.Analyzer {

    enum class SecurityState {
        SAFE,           // Single face, both eyes open
        LOCKED,         // No face detected (user looked away / asleep)
        INTRUDER,       // Multiple faces detected (shoulder surfer)
        LOOKED_AWAY     // Single face but eyes closed / not looking
    }

    private val _isSystemSafe = MutableStateFlow(false)
    val isSystemSafe: StateFlow<Boolean> = _isSystemSafe.asStateFlow()

    private val _securityState = MutableStateFlow(SecurityState.LOCKED)
    val securityState: StateFlow<SecurityState> = _securityState.asStateFlow()

    private val detector: FaceDetector

    init {
        val options = FaceDetectorOptions.Builder()
            .setPerformanceMode(FaceDetectorOptions.PERFORMANCE_MODE_FAST)
            .setClassificationMode(FaceDetectorOptions.CLASSIFICATION_MODE_ALL)
            .setMinFaceSize(0.15f)
            .build()

        detector = FaceDetection.getClient(options)
    }

    @SuppressLint("UnsafeOptInUsageError")
    override fun analyze(imageProxy: ImageProxy) {
        val mediaImage = imageProxy.image ?: run {
            imageProxy.close()
            return
        }

        val inputImage = InputImage.fromMediaImage(
            mediaImage,
            imageProxy.imageInfo.rotationDegrees
        )

        detector.process(inputImage)
            .addOnSuccessListener { faces ->
                evaluateFaces(faces.size, faces)
            }
            .addOnFailureListener {
                // On detection failure, default to unsafe
                _isSystemSafe.value = false
                _securityState.value = SecurityState.LOCKED
            }
            .addOnCompleteListener {
                imageProxy.close()
            }
    }

    private fun evaluateFaces(
        faceCount: Int,
        faces: List<com.google.mlkit.vision.face.Face>
    ) {
        when {
            faceCount == 0 -> {
                _isSystemSafe.value = false
                _securityState.value = SecurityState.LOCKED
            }
            faceCount > 1 -> {
                _isSystemSafe.value = false
                _securityState.value = SecurityState.INTRUDER
            }
            faceCount == 1 -> {
                val face = faces[0]
                val leftEyeOpen = face.leftEyeOpenProbability ?: 0f
                val rightEyeOpen = face.rightEyeOpenProbability ?: 0f

                if (leftEyeOpen < EYE_OPEN_THRESHOLD && rightEyeOpen < EYE_OPEN_THRESHOLD) {
                    _isSystemSafe.value = false
                    _securityState.value = SecurityState.LOOKED_AWAY
                } else {
                    _isSystemSafe.value = true
                    _securityState.value = SecurityState.SAFE
                }
            }
        }
    }

    fun release() {
        detector.close()
    }

    companion object {
        private const val EYE_OPEN_THRESHOLD = 0.1f
    }
}
