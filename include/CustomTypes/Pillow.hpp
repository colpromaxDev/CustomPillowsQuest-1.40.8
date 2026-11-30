#pragma once

#include "custom-types/shared/macros.hpp"
#include "UnityEngine/Texture2D.hpp"
#include "UnityEngine/MonoBehaviour.hpp"
#include "UnityEngine/Material.hpp"
#include "UnityEngine/Renderer.hpp"

// NOTE: this type (and Pile / PillowContainer) is referenced by name from container.pillows (the unity asset bundle),
// so its namespace, class name and field names have to stay exactly as they are.
DECLARE_CLASS_CODEGEN(CustomPillows, Pillow, UnityEngine::MonoBehaviour) {
    DECLARE_INSTANCE_FIELD(UnityEngine::Renderer*, pillowRenderer);
    DECLARE_INSTANCE_FIELD(UnityEngine::Material*, material);

    DECLARE_INSTANCE_METHOD(void, Awake);
    DECLARE_INSTANCE_METHOD(void, SetTexture, UnityEngine::Texture2D* texture);
};
