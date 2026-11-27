#pragma once
// Configuración propia de este juego (el resto de source/ es común a los ports iOS; maestra: Asphalt-Audi-RS3-iOS-vita).
#define PORT_NAME "James Cameron's Avatar"
#define PORT_SLUG "avatar"
#define PORT_EXEC "AVATAR"              // CFBundleExecutable
#define PORT_ROTATION 1                // Info.plist sin orientación; el juego llama setStatusBarOrientation (verificar)
#define PORT_2D 0
#define PORT_STRETCH 0
#define PORT_DEFAULT_FILTER FILTER_BILINEAR // 3D: evita pasada extra de sharp-bilinear para mantener 60 fps
#define PORT_TRIPLE_BUFFERING 1        // evita caídas a 30 fps por espera de VSync
#define PORT_GL_DIAG 0                 // 0 = sin capturas TGA ni glGetError/trazado por draw (60 fps)
#define PORT_SYSTEM_VERSION "3.1.3"    // MinimumOSVersion 2.2.1
#define PORT_DEVICE_MACHINE "iPhone2,1"
#define GLES_POOL_MB 16
#define PORT_ACCEL_FROM_STICK 1        // clase Accelerometer (UIAccelerometerDelegate)
#define PORT_SCREEN_W 320
#define PORT_SCREEN_H 480
#define PORT_SCREEN_SCALE 1.0f
// Zonas de controles táctiles en pantalla (480x320 apaisado): Pausa, Stick caminar, Saltar, Atacar.
#define PORT_HUD_ZONES {{10, 10, 56, 52}, {25, 210, 112, 290}, {410, 198, 478, 262}, {352, 245, 424, 318}}
#define PORT_DEFAULT_CONTROLS \
    "STICK 68 250 38\n" \
    "RSTICK 300 130 90\n" \
    "CROSS 445 230 Saltar\n" \
    "SQUARE 387 288 Disparar / Atacar\n" \
    "RTRIGGER 387 288 Disparar (alt)\n" \
    "CIRCLE 445 230 Saltar (alt)\n" \
    "START 30 28 Pausa\n"
