#include "ResourceManager.h"
#include "Logger.h"

namespace Core {

    std::map<std::string, Texture2D> ResourceManager::s_Textures;
    std::map<std::string, Model> ResourceManager::s_Models;

    Texture2D ResourceManager::LoadTexture(const std::string& name, const std::string& path) {
        if (s_Textures.find(name) != s_Textures.end()) {
            LOG_WARN("Texture already loaded: " + name);
            return s_Textures[name];
        }

        LOG_INFO("Loading Texture [" + name + "] from: " + path);
        Texture2D tex = ::LoadTexture(path.c_str());
        
        if (tex.id == 0) {
            LOG_ERROR("Failed to load texture: " + path);
        } else {
            s_Textures[name] = tex;
        }
        
        return tex;
    }

    Texture2D ResourceManager::GetTexture(const std::string& name) {
        if (s_Textures.find(name) == s_Textures.end()) {
            LOG_ERROR("Texture not found: " + name);
            // Return a default error texture or empty struct?
            // For now, let's return an empty one which might cause rendering issues but won't crash immediately unless used wrong
            return { 0 }; 
        }
        return s_Textures[name];
    }

    void ResourceManager::UnloadTexture(const std::string& name) {
        if (s_Textures.find(name) != s_Textures.end()) {
            ::UnloadTexture(s_Textures[name]);
            s_Textures.erase(name);
        }
    }

    Model ResourceManager::LoadModel(const std::string& name, const std::string& path) {
         if (s_Models.find(name) != s_Models.end()) {
            LOG_WARN("Model already loaded: " + name);
            return s_Models[name];
        }

        LOG_INFO("Loading Model [" + name + "] from: " + path);
        Model mod = ::LoadModel(path.c_str());
        
        // Raylib's LoadModel can return a valid struct even if file fails? 
        // Usually mesh count is 0 if failed.
        if (mod.meshCount == 0) {
            LOG_ERROR("Failed to load model: " + path);
        } else {
            s_Models[name] = mod;
        }

        return mod;
    }

    Model& ResourceManager::GetModel(const std::string& name) {
        if (s_Models.find(name) == s_Models.end()) {
            LOG_ERROR("Model not found: " + name);
            // We need a dummy static model to return ref to if failed
            static Model dummy = { 0 };
            return dummy;
        }
        return s_Models[name];
    }

    void ResourceManager::UnloadModel(const std::string& name) {
        if (s_Models.find(name) != s_Models.end()) {
            ::UnloadModel(s_Models[name]);
            s_Models.erase(name);
        }
    }

    void ResourceManager::UnloadAll() {
        LOG_INFO("Unloading all resources...");
        for (auto& pair : s_Textures) {
            ::UnloadTexture(pair.second);
        }
        s_Textures.clear();

        for (auto& pair : s_Models) {
            ::UnloadModel(pair.second);
        }
        s_Models.clear();
    }

}
