#pragma once

#include "custom-types/shared/macros.hpp"
#include "lapiz/shared/macros.hpp"
#include "System/Object.hpp"
#include "System/IDisposable.hpp"
#include "Zenject/IInitializable.hpp"
#include "Zenject/DiContainer.hpp"

#include "CustomTypes/PillowManagers/GlobalPillowManager.hpp"

DECLARE_CLASS_CODEGEN_INTERFACES(CustomPillows, GamePillowManager, System::Object, ::Zenject::IInitializable*, ::System::IDisposable*) {
    DECLARE_INSTANCE_FIELD_PRIVATE(GlobalPillowManager*, _globalPillowManager);
    DECLARE_INSTANCE_FIELD_PRIVATE(bool, _multiplayer);

    DECLARE_CTOR(ctor, ::Zenject::DiContainer* container, GlobalPillowManager* globalPillowManager);

    DECLARE_OVERRIDE_METHOD_MATCH(void, Initialize, &::Zenject::IInitializable::Initialize);
    DECLARE_OVERRIDE_METHOD_MATCH(void, Dispose, &::System::IDisposable::Dispose);
};
