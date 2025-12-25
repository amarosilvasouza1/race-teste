#pragma once

#include "core/Window.h"
#include "Car.h"
#include "World.h"
#include <memory>

namespace Game {

    class GameApp {
    public:
        GameApp();
        ~GameApp();

        void Run();

    private:
        void Init();
        void Update();
        void Draw();
        void Shutdown();

        std::unique_ptr<Core::Window> m_Window;
        bool m_Running;
        
        Car m_PlayerCar;
        World m_World;
        Camera3D m_Camera;
        
        // Camera Orbit
        float m_OrbitAngle; // Around Y axis (car)
        bool m_IsDragging;
        Vector2 m_LastMousePos;
    };

}
