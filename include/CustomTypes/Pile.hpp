#pragma once

#include "custom-types/shared/macros.hpp"
#include "lapiz/shared/macros.hpp"
#include "UnityEngine/MonoBehaviour.hpp"
#include "beatsaber-hook/shared/utils/typedefs-array.hpp"

#include "CustomTypes/Pillow.hpp"
#include "CustomTypes/TexturePool.hpp"

// see the note in Pillow.hpp
DECLARE_CLASS_CODEGEN(CustomPillows, Pile, UnityEngine::MonoBehaviour) {
    DECLARE_INSTANCE_FIELD(ArrayW<Pillow*>, pillows);
    DECLARE_INSTANCE_FIELD(int, pileType);
    DECLARE_INSTANCE_FIELD_PRIVATE(TexturePool*, _texturePool);

    DECLARE_INJECT_METHOD(void, Inject, TexturePool* texturePool);
    DECLARE_INSTANCE_METHOD(void, Start);
    DECLARE_INSTANCE_METHOD(void, Shuffle);

    public:
        void Hide(bool doHide = true);
};
