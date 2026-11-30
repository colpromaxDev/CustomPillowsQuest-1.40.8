#pragma once

#include "custom-types/shared/macros.hpp"
#include "lapiz/shared/macros.hpp"
#include "bsml/shared/macros.hpp"
#include "System/Object.hpp"
#include "System/IDisposable.hpp"
#include "Zenject/IInitializable.hpp"
#include "UnityEngine/Transform.hpp"
#include "GlobalNamespace/MainFlowCoordinator.hpp"
#include "beatsaber-hook/shared/utils/typedefs-list.hpp"

#include "CustomTypes/PillowManagers/GlobalPillowManager.hpp"
#include "UI/PillowSettingsFlowCoordinator.hpp"

DECLARE_CLASS_CODEGEN_INTERFACES(CustomPillows, PillowSettingsGameplaySetupView, System::Object, ::Zenject::IInitializable*, ::System::IDisposable*) {
    DECLARE_INSTANCE_FIELD(UnityEngine::Transform*, root);
    DECLARE_INSTANCE_FIELD(GlobalPillowManager*, globalPillowManager);
    DECLARE_INSTANCE_FIELD(PillowSettingsFlowCoordinator*, pillowSettingsFlowCoordinator);
    DECLARE_INSTANCE_FIELD(GlobalNamespace::MainFlowCoordinator*, mainFlowCoordinator);
    DECLARE_INSTANCE_FIELD(ListW<StringW>, constellationNames);

    DECLARE_INJECT_METHOD(void, Inject, GlobalNamespace::MainFlowCoordinator* mainFlowCoordinator, PillowSettingsFlowCoordinator* pillowSettingsFlowCoordinator, GlobalPillowManager* globalPillowManager);
    DECLARE_OVERRIDE_METHOD_MATCH(void, Initialize, &::Zenject::IInitializable::Initialize);
    DECLARE_OVERRIDE_METHOD_MATCH(void, Dispose, &::System::IDisposable::Dispose);

    DECLARE_BSML_PROPERTY(bool, Enabled);
    DECLARE_BSML_PROPERTY(bool, keepInLevel);
    DECLARE_BSML_PROPERTY(bool, keepInMulti);

    DECLARE_INSTANCE_METHOD(void, PostParse);
    DECLARE_INSTANCE_METHOD(void, OpenSettings);
    DECLARE_INSTANCE_METHOD(void, Shuffle);
    DECLARE_INSTANCE_METHOD(void, NextConstellation);
    DECLARE_INSTANCE_METHOD(void, PreviousConstellation);
    DECLARE_BSML_PROPERTY(ListW<StringW>, constellation_options);
    DECLARE_BSML_PROPERTY(StringW, constellation);
    DECLARE_CTOR(ctor);
};
