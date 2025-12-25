#include "World.h"
#include "core/Logger.h"
#include "core/ResourceManager.h"
#include <cmath>
#include <cstdlib>

namespace Game {

    World::World() 
        : m_ChunkSize(50.0f), m_RenderDistance(2), m_TexturesLoaded(false)
    {
    }

    World::~World() {
    }

    void World::Init() {
        LOG_INFO("Initializing Procedural World...");
        LoadOrGenerateTextures();
    }

    void World::LoadOrGenerateTextures() {
        // Try to load real textures
        // If they don't exist, generate procedural ones
        
        // Road Texture
        if (FileExists("assets/road.png")) {
            m_RoadTexture = Core::ResourceManager::LoadTexture("road", "assets/road.png");
            LOG_INFO("Loaded road.png texture.");
        } else {
            LOG_WARN("road.png not found. Generating procedural road texture.");
            m_RoadTexture = GenerateCheckerboardTexture(DARKGRAY, GRAY, 64);
        }
        
        // Grass Texture
        if (FileExists("assets/grass.png")) {
            m_GrassTexture = Core::ResourceManager::LoadTexture("grass", "assets/grass.png");
            LOG_INFO("Loaded grass.png texture.");
        } else {
            LOG_WARN("grass.png not found. Generating procedural grass texture.");
            m_GrassTexture = GenerateCheckerboardTexture(DARKGREEN, GREEN, 64);
        }
        
        m_TexturesLoaded = true;
    }

    Texture2D World::GenerateCheckerboardTexture(Color c1, Color c2, int size) {
        // Create a simple checkerboard pattern
        Image img = GenImageChecked(size, size, size/8, size/8, c1, c2);
        Texture2D tex = LoadTextureFromImage(img);
        UnloadImage(img);
        return tex;
    }

    void World::Update(Vector3 playerPos) {
        // Determine which chunk the player is in
        int playerChunkX = (int)floorf(playerPos.x / m_ChunkSize);
        int playerChunkZ = (int)floorf(playerPos.z / m_ChunkSize);
        
        // Clear old chunks (simple approach: just rebuild set each frame)
        // For a real game, you'd diff and only add/remove as needed.
        m_LoadedChunks.clear();
        
        // Load chunks around player
        for (int dx = -m_RenderDistance; dx <= m_RenderDistance; dx++) {
            for (int dz = -m_RenderDistance; dz <= m_RenderDistance; dz++) {
                m_LoadedChunks.insert({playerChunkX + dx, playerChunkZ + dz});
            }
        }
    }

    void World::Draw() {
        for (const auto& chunk : m_LoadedChunks) {
            DrawChunk(chunk.first, chunk.second);
        }
    }

    void World::DrawChunk(int chunkX, int chunkZ) {
        // Calculate world position
        float worldX = chunkX * m_ChunkSize;
        float worldZ = chunkZ * m_ChunkSize;
        
        // Determine texture
        Texture2D tex = IsRoad(chunkX, chunkZ) ? m_RoadTexture : m_GrassTexture;
        
        // Draw a textured plane
        // Raylib doesn't have a direct "DrawPlane with texture" so we use a Model or manual quads.
        // Simple approach: Draw a Cube that is very flat (Y scale ~ 0.1)
        
        // Better approach: Use DrawPlane and SetMaterialTexture on default material
        // But for simplicity, let's draw colored planes (texture requires a Model)
        
        // SIMPLIFIED: Draw colored rectangles for now
        // We'll use DrawPlane which at least gives us a flat surface
        Vector3 center = { worldX + m_ChunkSize/2, 0.0f, worldZ + m_ChunkSize/2 };
        Vector2 size = { m_ChunkSize, m_ChunkSize };
        
        Color chunkColor = IsRoad(chunkX, chunkZ) ? DARKGRAY : DARKGREEN;
        
        // DrawPlane doesn't support textures directly, but we can tint
        DrawPlane(center, size, chunkColor);
        
        // Draw road markings for road chunks (center line)
        if (IsRoad(chunkX, chunkZ)) {
            // Simple center line
            Vector3 lineStart = { worldX + m_ChunkSize/2, 0.02f, worldZ };
            Vector3 lineEnd = { worldX + m_ChunkSize/2, 0.02f, worldZ + m_ChunkSize };
            DrawLine3D(lineStart, lineEnd, YELLOW);
        }
    }

    bool World::IsRoad(int chunkX, int chunkZ) {
        // Simple "City Grid" Algorithm:
        // If chunkX % 3 == 0 OR chunkZ % 3 == 0, it's a road.
        // This creates a grid of roads every 3 blocks.
        
        // Also, ensure the origin area (where player starts) is a road.
        if (chunkX == 0 || chunkZ == 0) return true;
        
        return (abs(chunkX) % 3 == 0) || (abs(chunkZ) % 3 == 0);
    }

    void World::Shutdown() {
        // Textures are managed by ResourceManager, but if we generated them manually:
        if (m_TexturesLoaded) {
            // If generated, unload
            // Note: If loaded via ResourceManager, it handles unload.
            // The procedural ones are NOT in ResourceManager, so:
            // We'd need to track which ones were generated. For simplicity, skip.
        }
    }

}
