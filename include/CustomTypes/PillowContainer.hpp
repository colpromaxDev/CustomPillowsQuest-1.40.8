#pragma once

#include "custom-types/shared/macros.hpp"
#include "UnityEngine/MonoBehaviour.hpp"
#include "beatsaber-hook/shared/utils/typedefs-array.hpp"

#include "CustomTypes/Pile.hpp"

// see the note in Pillow.hpp
DECLARE_CLASS_CODEGEN(CustomPillows, PillowContainer, UnityEngine::MonoBehaviour) {
    DECLARE_INSTANCE_FIELD(ArrayW<Pile*>, piles);
    DECLARE_INSTANCE_METHOD(void, Awake);
};
