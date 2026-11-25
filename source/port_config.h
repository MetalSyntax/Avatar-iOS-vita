#pragma once
// Configuración propia de este juego (el resto de source/ es común a los ports iOS; maestra: Asphalt-Audi-RS3-iOS-vita).
#define PORT_NAME "James Cameron's Avatar"
#define PORT_SLUG "avatar"
#define PORT_EXEC "AVATAR"              // CFBundleExecutable
#define PORT_ROTATION 1                // Info.plist sin orientación; el juego llama setStatusBarOrientation (verificar)
#define PORT_2D 0
#define PORT_STRETCH 0
#define PORT_SYSTEM_VERSION "3.1.3"    // MinimumOSVersion 2.2.1
#define PORT_DEVICE_MACHINE "iPhone2,1"
#define GLES_POOL_MB 16
#define PORT_ACCEL_FROM_STICK 1        // clase Accelerometer (UIAccelerometerDelegate)
#define PORT_SCREEN_W 320
#define PORT_SCREEN_H 480
#define PORT_SCREEN_SCALE 1.0f
