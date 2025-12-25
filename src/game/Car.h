#pragma once

#include "raylib.h"
#include <string>

namespace Game {

    class Car {
    public:
        Car();
        ~Car();

        void Init(Vector3 startPos);
        void Update(float dt);
        void Draw();

        Vector3 GetPosition() const { return m_Position; }
        float GetRotation() const { return m_Rotation; }
        float GetSpeed() const { return m_Speed; }

    private:
        Vector3 m_Position;
        Vector3 m_Velocity; // NEW: Vector based velocity
        float m_Rotation; // In degrees, around Y axis
        float m_Speed; // Valid magnitude for display
        
        // Physics Params
        float m_Acceleration;
        float m_BrakeForce;
        float m_MaxSpeed;
        float m_TurnSpeed;
        float m_Drag;
        float m_RollingResistance;
        float m_GripFactor; // 1.0 = tracks, 0.0 = ice
        float m_DriftFactor; // Grip when handbraking
        
        // Assets names (keys for ResourceManager)
        std::string m_ModelKey;
        std::string m_TextureKey;

        // 0-100 Tracker
        float m_Timer0to100;
        float m_LastRecord0to100;
        bool m_IsTracking0to100;

    public:
        float GetLastRecord0to100() const { return m_LastRecord0to100; }
        float GetTimer() const { return m_Timer0to100; }
        bool IsTracking() const { return m_IsTracking0to100; }
    };

}
