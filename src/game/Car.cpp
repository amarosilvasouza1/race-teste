#include "Car.h"
#include "core/Input.h"
#include "core/ResourceManager.h"
#include "raymath.h"
#include "core/Logger.h"
#include "rlgl.h"
#include <cmath>

namespace Game {

    Car::Car() 
        : m_Position({0}), m_Velocity({0}), m_Rotation(0), m_Speed(0),
          m_Acceleration(25.0f), m_BrakeForce(40.0f), m_MaxSpeed(60.0f), 
          m_TurnSpeed(120.0f), m_Drag(0.5f), m_RollingResistance(2.0f),
          m_GripFactor(10.0f), m_DriftFactor(2.0f)
    {
    }

    Car::~Car() {
    }

    void Car::Init(Vector3 startPos) {
        LOG_INFO("Initializing Car Physics (Stable Drift)...");
        m_Position = startPos;
        m_Velocity = { 0, 0, 0 };
        m_Rotation = 0.0f;
        m_Speed = 0.0f;

        // Tweakable Physics - SIMPLIFIED & STABLE
        m_Acceleration = 25.0f; 
        m_BrakeForce = 35.0f;
        m_MaxSpeed = 60.0f; // Hard cap
        m_TurnSpeed = 120.0f;
        m_Drag = 0.02f;       // Lower drag
        m_RollingResistance = 3.0f;
        m_GripFactor = 8.0f;  
        m_DriftFactor = 1.5f; 

        m_Timer0to100 = 0.0f;
        m_LastRecord0to100 = 0.0f;
        m_IsTracking0to100 = false;

        // Load Model
        std::string modelPath = "assets/2015-porsche-cayman-gt4/source/2015 Porsche Cayman GT4.glb";
        Core::ResourceManager::LoadModel("car", modelPath);
        
        Model& storedModel = Core::ResourceManager::GetModel("car");
        
        for(int i=0; i<storedModel.materialCount; i++) {
             storedModel.materials[i].maps[MATERIAL_MAP_DIFFUSE].color = WHITE;
        }
    }

    void Car::Update(float dt) {
        // Clamp dt to prevent physics explosion on lag spikes
        if (dt > 0.1f) dt = 0.1f;
        
        // Controls
        bool gas = Core::Input::IsKeyDown(KEY_UP) || Core::Input::IsKeyDown(KEY_W);
        bool brake = Core::Input::IsKeyDown(KEY_DOWN) || Core::Input::IsKeyDown(KEY_S);
        bool handbrake = Core::Input::IsKeyDown(KEY_SPACE);
        bool turnLeft = Core::Input::IsKeyDown(KEY_LEFT) || Core::Input::IsKeyDown(KEY_A);
        bool turnRight = Core::Input::IsKeyDown(KEY_RIGHT) || Core::Input::IsKeyDown(KEY_D);

        // Direction vectors
        float rad = m_Rotation * DEG2RAD;
        Vector3 forwardDir = { sinf(rad), 0.0f, cosf(rad) };
        Vector3 rightDir = { cosf(rad), 0.0f, -sinf(rad) };

        // Current forward speed (can be negative if going backwards)
        float forwardSpeed = Vector3DotProduct(m_Velocity, forwardDir);
        float sideSpeed = Vector3DotProduct(m_Velocity, rightDir);

        // === ACCELERATION / BRAKING ===
        if (gas) {
            forwardSpeed += m_Acceleration * dt;
        }
        if (brake) {
            if (forwardSpeed > 0.5f) {
                // Braking
                forwardSpeed -= m_BrakeForce * dt;
            } else {
                // Reverse
                forwardSpeed -= m_Acceleration * 0.5f * dt;
            }
        }

        // === FRICTION / DRAG ===
        // Drag proportional to speed squared
        float dragForce = m_Drag * forwardSpeed * fabsf(forwardSpeed);
        forwardSpeed -= dragForce * dt;
        
        // Rolling resistance (linear)
        if (!gas && !brake) {
            if (forwardSpeed > 0) {
                forwardSpeed -= m_RollingResistance * dt;
                if (forwardSpeed < 0) forwardSpeed = 0;
            } else if (forwardSpeed < 0) {
                forwardSpeed += m_RollingResistance * dt;
                if (forwardSpeed > 0) forwardSpeed = 0;
            }
        }

        // === SPEED LIMITS ===
        if (forwardSpeed > m_MaxSpeed) forwardSpeed = m_MaxSpeed;
        if (forwardSpeed < -m_MaxSpeed * 0.3f) forwardSpeed = -m_MaxSpeed * 0.3f; // 30% max reverse

        // === TURNING ===
        if (fabsf(forwardSpeed) > 0.5f) {
            float turnDir = 0.0f;
            if (turnLeft) turnDir = 1.0f;
            if (turnRight) turnDir = -1.0f;
            
            // Invert steering when reversing
            if (forwardSpeed < 0) turnDir *= -1.0f;
            
            m_Rotation += turnDir * m_TurnSpeed * dt;
        }

        // === LATERAL GRIP (Drift System) ===
        // Side velocity decays based on grip
        float grip = handbrake ? m_DriftFactor : m_GripFactor;
        sideSpeed -= sideSpeed * grip * dt;
        
        // Clamp side speed to prevent explosion
        if (fabsf(sideSpeed) > 30.0f) {
            sideSpeed = (sideSpeed > 0 ? 30.0f : -30.0f);
        }

        // === REBUILD VELOCITY FROM COMPONENTS ===
        m_Velocity = Vector3Add(
            Vector3Scale(forwardDir, forwardSpeed),
            Vector3Scale(rightDir, sideSpeed)
        );

        // === UPDATE POSITION ===
        m_Position = Vector3Add(m_Position, Vector3Scale(m_Velocity, dt));

        // === STORE SPEED FOR UI ===
        m_Speed = forwardSpeed;

        // === 0-100 TIMER ===
        float speedKmh = fabsf(m_Speed) * (220.0f / 60.0f);
        
        if (speedKmh < 1.0f) {
            m_IsTracking0to100 = false;
            m_Timer0to100 = 0.0f;
        } else if (speedKmh < 100.0f) {
            if (!m_IsTracking0to100 && gas && forwardSpeed > 0) m_IsTracking0to100 = true;
            if (m_IsTracking0to100) m_Timer0to100 += dt;
        } else if (speedKmh >= 100.0f && m_IsTracking0to100) {
            m_LastRecord0to100 = m_Timer0to100;
            m_IsTracking0to100 = false;
            LOG_INFO("0-100 Time: " + std::to_string(m_Timer0to100) + "s");
        }
    }

    void Car::Draw() {
        Model model = Core::ResourceManager::GetModel("car");
        
        if (model.meshCount > 0) {
             Vector3 axis = { 0.0f, 1.0f, 0.0f };
             float scale = 1.0f; 
             DrawModelEx(model, m_Position, axis, m_Rotation, { scale, scale, scale }, WHITE);
        } else {
            rlPushMatrix();
            rlTranslatef(m_Position.x, m_Position.y, m_Position.z);
            rlRotatef(m_Rotation, 0.0f, 1.0f, 0.0f);
            
            DrawCube({0,0.5f,0}, 2.0f, 1.0f, 4.0f, PURPLE);
            DrawCube({0,0.5f,2.0f}, 1.8f, 0.5f, 0.5f, BLACK); 
            
            rlPopMatrix();
        }
    }

}
