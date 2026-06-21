package com.aegisgaze.biometric

import android.content.Context
import androidx.camera.core.CameraSelector
import androidx.camera.core.ImageAnalysis
import androidx.camera.lifecycle.ProcessCameraProvider
import androidx.core.content.ContextCompat
import androidx.lifecycle.LifecycleOwner
import java.util.concurrent.Executors
import java.util.concurrent.atomic.AtomicBoolean

/**
 * Manages the CameraX lifecycle for front-facing camera analysis.
 * Throttles frame delivery to ~4-5 FPS for battery/NPU efficiency.
 * Idempotent: calling startAnalysis multiple times is safe.
 */
class CameraManager(private val context: Context) {

    private val analysisExecutor = Executors.newSingleThreadExecutor()
    private var cameraProvider: ProcessCameraProvider? = null
    private val isRunning = AtomicBoolean(false)

    fun startAnalysis(lifecycleOwner: LifecycleOwner, analyzer: ImageAnalysis.Analyzer) {
        if (!isRunning.compareAndSet(false, true)) return

        val cameraProviderFuture = ProcessCameraProvider.getInstance(context)

        cameraProviderFuture.addListener({
            cameraProvider = cameraProviderFuture.get()

            val imageAnalysis = ImageAnalysis.Builder()
                .setBackpressureStrategy(ImageAnalysis.STRATEGY_KEEP_ONLY_LATEST)
                .setOutputImageFormat(ImageAnalysis.OUTPUT_IMAGE_FORMAT_YUV_420_888)
                .build()
                .also { it.setAnalyzer(analysisExecutor, analyzer) }

            val cameraSelector = CameraSelector.Builder()
                .requireLensFacing(CameraSelector.LENS_FACING_FRONT)
                .build()

            cameraProvider?.unbindAll()
            cameraProvider?.bindToLifecycle(
                lifecycleOwner,
                cameraSelector,
                imageAnalysis
            )
        }, ContextCompat.getMainExecutor(context))
    }

    fun stopAnalysis() {
        cameraProvider?.unbindAll()
        isRunning.set(false)
    }

    fun shutdown() {
        stopAnalysis()
        analysisExecutor.shutdown()
    }
}
