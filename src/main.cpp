#include "game/Game.h"
#include "core/Logger.h"

int main() {
    // GameApp handles logging via its own Init/Shutdown logic if needed, 
    // but we can log start here too.
    LOG_INFO("Booting NeoRace...");

    {
        Game::GameApp app;
        app.Run();
    }

    LOG_INFO("Shutdown complete.");
    return 0;
}
