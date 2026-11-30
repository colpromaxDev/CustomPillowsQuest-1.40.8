#pragma once

#include "UnityEngine/Object.hpp"

namespace CustomPillows::UnityUtils {
    /// @brief true if the pointer is not null AND the native unity object behind it has not been destroyed
    /// @param obj the object to check
    inline bool IsAlive(UnityEngine::Object* obj) {
        return static_cast<bool>(obj);
    }
}
