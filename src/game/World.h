#pragma once

#include "raylib.h"
#include <vector>
#include <unordered_set>
#include <string>

namespace Game {

    // Simple hash for Vector2 grid coordinates
    struct ChunkCoordHash {
        size_t operator()(const std::pair<int, int>& p) const {
            return std::hash<int>()(p.first) ^ (std::hash<int>()(p.second) << 16);
        }
    };

    class World {
    public:
        World();
        ~World();

        void Init();
        void Update(Vector3 playerPos);
        void Draw();
        void Shutdown();

    private:
        // Chunk Management
        float m_ChunkSize;       // Size of each chunk in world units
        int m_RenderDistance;    // How many chunks to render around player
        
        std::unordered_set<std::pair<int, int>, ChunkCoordHash> m_LoadedChunks;
        
        // Textures
        Texture2D m_RoadTexture;
        Texture2D m_GrassTexture;
        bool m_TexturesLoaded;
        
        // Helpers
        void LoadOrGenerateTextures();
        Texture2D GenerateCheckerboardTexture(Color c1, Color c2, int size);
        void DrawChunk(int chunkX, int chunkZ);
        bool IsRoad(int chunkX, int chunkZ); // Determines if chunk is road or grass
    };

}
