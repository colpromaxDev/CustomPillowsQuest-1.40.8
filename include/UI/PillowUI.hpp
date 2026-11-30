#pragma once

#include "custom-types/shared/macros.hpp"
#include "lapiz/shared/macros.hpp"
#include "System/Object.hpp"
#include "System/IDisposable.hpp"
#include "Zenject/IInitializable.hpp"
#include "GlobalNamespace/MainFlowCoordinator.hpp"
#include "bsml/shared/BSML/MenuButtons/MenuButton.hpp"

#include "UI/PillowSettingsFlowCoordinator.hpp"

DECLARE_CLASS_CODEGEN_INTERFACES(CustomPillows, PillowUI, System::Object, ::System::IDisposable*, ::Zenject::IInitializable*) {
    DECLARE_INSTANCE_FIELD_PRIVATE(PillowSettingsFlowCoordinator*, _pillowSettingsFlowCoordinator);
    DECLARE_INSTANCE_FIELD_PRIVATE(GlobalNamespace::MainFlowCoordinator*, _mainFlowCoordinator);
    DECLARE_INSTANCE_FIELD_PRIVATE(BSML::MenuButton*, _menuButton);

    DECLARE_CTOR(ctor, GlobalNamespace::MainFlowCoordinator* mainFlowCoordinator, PillowSettingsFlowCoordinator* pillowSettingsFlowCoordinator);
    DECLARE_INSTANCE_METHOD(void, ShowFlow);
    DECLARE_OVERRIDE_METHOD_MATCH(void, Initialize, &::Zenject::IInitializable::Initialize);
    DECLARE_OVERRIDE_METHOD_MATCH(void, Dispose, &::System::IDisposable::Dispose);
};
