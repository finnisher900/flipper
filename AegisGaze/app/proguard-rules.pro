# AegisGaze ProGuard Rules

# Keep SQLCipher native libs
-keep class net.sqlcipher.** { *; }
-keep class net.sqlcipher.database.** { *; }

# Keep ML Kit face detection
-keep class com.google.mlkit.** { *; }

# Keep Compose
-dontwarn androidx.compose.**
