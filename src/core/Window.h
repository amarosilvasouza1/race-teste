#pragma once

#include <string>
#include "raylib.h"

namespace Core {

    class Window {
    public:
        Window(int width, int height, const std::string& title);
        ~Window();

        bool ShouldClose() const;
        void BeginDraw();
        void EndDraw();
        
        // Disable copying
        Window(const Window&) = delete;
        Window& operator=(const Window&) = delete;
    };

}
