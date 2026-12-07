#include <Arduino.h>
#include "config.h"
#include "app.h"
#include "screens/splash_screen.h"
#include "screens/menu_screen.h"
#include "screens/file_browser.h"
#include "screens/editor_screen.h"

// --- Globals -----------------------------------------------------------
App g_app;

// --- setup -------------------------------------------------------------
void setup(void)
{
    Serial.begin(115200);
    delay(200); // let serial settle

    DEBUG_PRINT("[main] %s v%s starting\n", APP_NAME, APP_VERSION);

    if (!g_app.init()) {
        DEBUG_PRINT("[main] FATAL: app init failed\n");
        while (true) {
            delay(1000); // halt; hardware issue likely (unassigned TBD pins)
        }
    }

    // Register screens
    g_app.screens()->addScreen(new SplashScreen(&g_app));
    g_app.screens()->addScreen(new MenuScreen(&g_app));
    g_app.screens()->addScreen(new FileBrowser(&g_app));
    g_app.screens()->addScreen(new EditorScreen(&g_app));

    // Boot to splash
    g_app.screens()->switchTo("splash");

    DEBUG_PRINT("[main] setup complete\n");
}

// --- loop --------------------------------------------------------------
void loop(void)
{
    g_app.run();
    // Small yield keeps the watchdog happy on ESP32-S3.
    delay(5);
}
