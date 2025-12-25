#pragma once

#include "raylib.h"
#include <string>
#include <map>

namespace Core {

    class ResourceManager {
    public:
        // Textures
        static Texture2D LoadTexture(const std::string& name, const std::string& path);
        static Texture2D GetTexture(const std::string& name);
        static void UnloadTexture(const std::string& name);

        // Models
        static Model LoadModel(const std::string& name, const std::string& path);
        static Model& GetModel(const std::string& name);
        static void UnloadModel(const std::string& name);

        static void UnloadAll();

    private:
        static std::map<std::string, Texture2D> s_Textures;
        static std::map<std::string, Model> s_Models;
    };

}
