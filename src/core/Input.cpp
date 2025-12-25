#include "Input.h"

namespace Core {

    bool Input::IsKeyPressed(int key) {
        return ::IsKeyPressed(key);
    }

    bool Input::IsKeyDown(int key) {
        return ::IsKeyDown(key);
    }

    bool Input::IsKeyReleased(int key) {
        return ::IsKeyReleased(key);
    }

    bool Input::IsMouseButtonPressed(int button) {
        return ::IsMouseButtonPressed(button);
    }

    bool Input::IsMouseButtonDown(int button) {
        return ::IsMouseButtonDown(button);
    }

}
