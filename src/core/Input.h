#pragma once

#include "raylib.h"

namespace Core {

    class Input {
    public:
        static bool IsKeyPressed(int key);
        static bool IsKeyDown(int key);
        static bool IsKeyReleased(int key);
        
        static bool IsMouseButtonPressed(int button);
        static bool IsMouseButtonDown(int button);
    };

}
