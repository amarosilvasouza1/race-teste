#include "Game.h"
#include "core/Logger.h"
#include "core/Input.h"
#include "raymath.h" // For Lerp, Vector2, etc.

namespace Game {

    GameApp::GameApp() : m_Running(true) {
        Init();
    }

    GameApp::~GameApp() {
        Shutdown();
    }

    void GameApp::Init() {
        LOG_INFO("Initializing Game...");
        
        m_Window = std::make_unique<Core::Window>(1280, 720, "NeoRace - NFS Style");

        // Camera Setup
        m_Camera.position = { 0.0f, 10.0f, 10.0f };
        m_Camera.target = { 0.0f, 0.0f, 0.0f };
        m_Camera.up = { 0.0f, 1.0f, 0.0f };
        m_Camera.fovy = 45.0f;
        m_Camera.projection = CAMERA_PERSPECTIVE;

        m_PlayerCar.Init({0, 0, 0});
        m_World.Init();
        
        m_OrbitAngle = 0.0f;
        m_IsDragging = false;
        m_LastMousePos = { 0 };

        // Hide Cursor
        DisableCursor();
    }

    void GameApp::Run() {
        LOG_INFO("Entering Game Loop...");

        while (m_Running && !m_Window->ShouldClose()) {
            Update();
            Draw();
        }
    }

    void GameApp::Update() {
        if (Core::Input::IsKeyPressed(KEY_ESCAPE)) {
            m_Running = false;
        }

        // Update Car
        m_PlayerCar.Update(GetFrameTime());

        // Camera Orbit Logic
        // Check Mouse Input
        if (Core::Input::IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
            Vector2 mouseDelta = GetMouseDelta();
            m_OrbitAngle += mouseDelta.x * 0.5f; // Sensitivity
            m_IsDragging = true;
        } else {
            m_IsDragging = false;
            // Smooth Return
            m_OrbitAngle = Lerp(m_OrbitAngle, 0.0f, 5.0f * GetFrameTime());
            // If close to 0, snap
            if (fabs(m_OrbitAngle) < 0.1f) m_OrbitAngle = 0.0f;
        }

        // Camera Follow Logic (Simple)
        Vector3 carPos = m_PlayerCar.GetPosition();
        float carRot = m_PlayerCar.GetRotation(); // Car's forward rotation in degrees
        
        // Combined Rotation: Car Rotation + Orbit Angle
        float totalRot = carRot + m_OrbitAngle;

        // Calculate camera position behind the car
        // Offset: Behind by 6 units, Start by 3 units up
        float dist = 6.0f;
        float height = 3.0f;
        float rad = totalRot * DEG2RAD;
        
        m_Camera.position.x = carPos.x - sinf(rad) * dist;
        m_Camera.position.z = carPos.z - cosf(rad) * dist;
        m_Camera.position.y = carPos.y + height;
        
        m_Camera.target = { carPos.x, carPos.y + 1.0f, carPos.z };
        
        // Update World
        m_World.Update(carPos);
    }

    void GameApp::Draw() {
        m_Window->BeginDraw();

            BeginMode3D(m_Camera);
                
                // Draw World (Procedural Ground)
                m_World.Draw();
                
                // Draw Car
                m_PlayerCar.Draw();

            EndMode3D();

            DrawText("NeoRace - Pre-Alpha", 10, 10, 20, DARKGRAY);
            DrawText(TextFormat("Speed: %.0f km/h", fabsf(m_PlayerCar.GetSpeed()) * (220.0f/60.0f)), 10, 40, 20, BLACK);
            
            if (m_PlayerCar.IsTracking()) {
                DrawText(TextFormat("0-100: %.2fs", m_PlayerCar.GetTimer()), 10, 70, 20, RED);
            } else if (m_PlayerCar.GetLastRecord0to100() > 0.0f) {
                DrawText(TextFormat("Last 0-100: %.2fs", m_PlayerCar.GetLastRecord0to100()), 10, 70, 20, GREEN);
            }
            
            DrawFPS(10, 100);

        m_Window->EndDraw();
    }

    void GameApp::Shutdown() {
        LOG_INFO("Shutting down Game...");
        // Resources will be cleaned up automatically or here if needed
    }

}
