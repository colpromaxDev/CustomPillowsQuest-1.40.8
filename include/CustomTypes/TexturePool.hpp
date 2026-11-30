#pragma once

#include "custom-types/shared/macros.hpp"
#include "custom-types/shared/coroutine.hpp"
#include "UnityEngine/Texture2D.hpp"
#include "UnityEngine/Sprite.hpp"
#include "System/Object.hpp"
#include "System/IDisposable.hpp"
#include "beatsaber-hook/shared/utils/typedefs-wrappers.hpp"

#include <functional>
#include <map>
#include <string>
#include <string_view>
#include <vector>

// The textures are kept in plain c++ containers. SafePtrUnity holds a gc handle so the managed texture objects stay alive
DECLARE_CLASS_CODEGEN_INTERFACES(CustomPillows, TexturePool, System::Object, ::System::IDisposable*) {
    DECLARE_OVERRIDE_METHOD_MATCH(void, Dispose, &::System::IDisposable::Dispose);
    DECLARE_CTOR(ctor);

    public:
        /// @brief gets a texture by name, or a random active one if the name is empty
        UnityEngine::Texture2D* GetTexture(std::string_view name);
        UnityEngine::Sprite* GetSprite(std::string_view name);

        void ActivateTexture(std::string_view name);
        void DeactivateTexture(std::string_view name);

        const std::vector<std::string>& get_activeNames() const { return activeNames; }
        const std::vector<std::string>& get_inactiveNames() const { return inactiveNames; }

        custom_types::Helpers::Coroutine LoadTextures(std::function<void(void)> onFinished = nullptr);

    private:
        std::map<std::string, SafePtrUnity<UnityEngine::Texture2D>, std::less<>> allTextures;
        std::vector<std::string> activeNames;
        std::vector<std::string> inactiveNames;
        bool loading;
        bool loaded;
};
