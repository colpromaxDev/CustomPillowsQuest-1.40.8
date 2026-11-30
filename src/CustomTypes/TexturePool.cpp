#include "CustomTypes/TexturePool.hpp"
#include "Utils/FileUtils.hpp"
#include "Utils/UnityUtils.hpp"
#include "static-defines.hpp"
#include "config.hpp"

#include "UnityEngine/SpriteMeshType.hpp"
#include "UnityEngine/Rect.hpp"
#include "UnityEngine/Vector2.hpp"
#include "UnityEngine/Vector4.hpp"

#include <algorithm>
#include <array>
#include <stdlib.h>

#include "logging.hpp"

DEFINE_TYPE(CustomPillows, TexturePool);

using namespace UnityEngine;

namespace CustomPillows {
    void TexturePool::ctor() {
        // constructs the c++ members (maps / vectors)
        INVOKE_CTOR();

        loading = false;
        loaded = false;
    }

    Texture2D* TexturePool::GetTexture(std::string_view name) {
        Texture2D* result = Texture2D::get_blackTexture();
        if (name.empty()) {
            DEBUG("Name was empty, getting a random texture");
            if (!activeNames.empty()) {
                // choose a random one from active
                auto& chosen = activeNames[rand() % activeNames.size()];
                auto itr = allTextures.find(chosen);
                if (itr != allTextures.end() && itr->second.isAlive()) {
                    result = itr->second.ptr();
                }
            }
        } else {
            // give the exact one from all
            auto itr = allTextures.find(name);
            if (itr != allTextures.end() && itr->second.isAlive()) {
                result = itr->second.ptr();
            }
        }
        return result;
    }

    Sprite* TexturePool::GetSprite(std::string_view name) {
        auto texture = GetTexture(name);
        return Sprite::Create(texture, Rect(0.0f, 0.0f, (float)texture->get_width(), (float)texture->get_height()), Vector2(0.5f,0.5f), 1024.0f, 1u, SpriteMeshType::FullRect, Vector4(0.0f, 0.0f, 0.0f, 0.0f), false);
    }

    void TexturePool::ActivateTexture(std::string_view name) {
        INFO("Activating Texture `{}`", name);
        if (allTextures.find(name) == allTextures.end()) return;

        std::erase(inactiveNames, name);
        if (std::find(activeNames.begin(), activeNames.end(), name) == activeNames.end()) {
            activeNames.emplace_back(name);
        }
    }

    void TexturePool::DeactivateTexture(std::string_view name) {
        INFO("Deactivating Texture `{}`", name);
        if (allTextures.find(name) == allTextures.end()) return;

        std::erase(activeNames, name);
        if (std::find(inactiveNames.begin(), inactiveNames.end(), name) == inactiveNames.end()) {
            inactiveNames.emplace_back(name);
        }
    }

    custom_types::Helpers::Coroutine TexturePool::LoadTextures(std::function<void(void)> onFinished) {
        if (loading || loaded) co_return;
        loading = true;

        // do something where we load all the textures in the texture dir
        std::vector<std::string> all{};
        FileUtils::GetFilesInFolderPath("", IMAGEPATH, all);

        DEBUG("Found {} files in " IMAGEPATH, all.size());
        // yield since we just traversed the folder
        co_yield nullptr;

        static std::array<std::string, 3> allowedExtensions {
            "png", "jpg", "jpeg"
        };

        int count = 0;
        for (auto file : all) {
            // get the file ext
            std::string ext{FileUtils::GetExtension(file)};
            // lowercase it
            for (auto& c : ext) c = tolower(c);

            DEBUG("File {} with ext `{}`", file, ext);

            auto allowedItr = std::find(allowedExtensions.begin(), allowedExtensions.end(), ext);

            // if the extension is not allowed, skip file
            if (allowedItr == allowedExtensions.end()) continue;

            // load texture
            auto tex = FileUtils::FileToTexture(IMAGEPATH + file);
            if (!tex) {
                ERROR("Could not load texture from file {}", file);
                continue;
            }

            std::string justFileName{FileUtils::GetFileName(file, true)};
            allTextures.erase(justFileName);
            allTextures.emplace(justFileName, tex);

            auto activeItr = std::find(config.lastActiveTextures.begin(), config.lastActiveTextures.end(), justFileName);
            if (activeItr != config.lastActiveTextures.end()) {
                // if found, it's active!
                ActivateTexture(justFileName);
            } else {
                // if not, inactive!
                DeactivateTexture(justFileName);
            }

            if ((count++) % 5 == 0) {
                // yield after some textures to space things out more
                co_yield nullptr;
            }
        }

        loaded = true;

        if (onFinished)
            onFinished();

        loading = false;
        co_return;
    }

    void TexturePool::Dispose() {
        for (auto& [name, texture] : allTextures) {
            if (texture.isAlive()) {
                UnityEngine::Object::DestroyImmediate(texture.ptr());
            }
        }
        allTextures.clear();
        activeNames.clear();
        inactiveNames.clear();
        loading = false;
        loaded = false;
    }
}
