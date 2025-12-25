#include "Window.h"
#include "Logger.h"

namespace Core {

    Window::Window(int width, int height, const std::string& title) {
        LOG_INFO("Initializing Window: " + title);
        
        // Raylib Init
        InitWindow(width, height, title.c_str());
        SetTargetFPS(60);
        
        if (!IsWindowReady()) {
            LOG_FATAL("Failed to create Raylib window!");
        }
        
        LOG_INFO("Window initialized successfully.");
    }

    Window::~Window() {
        LOG_INFO("Closing Window...");
        CloseWindow();
    }

    bool Window::ShouldClose() const {
        return WindowShouldClose();
    }

    void Window::BeginDraw() {
        BeginDrawing();
        ClearBackground(RAYWHITE);
    }

    void Window::EndDraw() {
        EndDrawing();
    }

}
