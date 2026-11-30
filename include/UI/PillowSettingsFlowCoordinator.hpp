#pragma once

#include "custom-types/shared/macros.hpp"
#include "lapiz/shared/macros.hpp"
#include "HMUI/FlowCoordinator.hpp"
#include "HMUI/ViewController.hpp"

#include "UI/ConfigViewController.hpp"
#include "UI/TextureSelectionViewController.hpp"

DECLARE_CLASS_CODEGEN(CustomPillows, PillowSettingsFlowCoordinator, HMUI::FlowCoordinator) {

    DECLARE_INSTANCE_FIELD(ConfigViewController*, configViewController);
    DECLARE_INSTANCE_FIELD(TextureSelectionViewController*, textureSelectionViewController);
    DECLARE_INSTANCE_FIELD_PRIVATE(HMUI::FlowCoordinator*, _parent);

    DECLARE_INJECT_METHOD(void, Inject, ConfigViewController* configViewController, TextureSelectionViewController* textureSelectionViewController);
    DECLARE_OVERRIDE_METHOD_MATCH(void, DidActivate, &HMUI::FlowCoordinator::DidActivate, bool firstActivation, bool addedToHierarchy, bool screenSystemEnabling);
    DECLARE_OVERRIDE_METHOD_MATCH(void, BackButtonWasPressed, &HMUI::FlowCoordinator::BackButtonWasPressed, HMUI::ViewController* topViewController);

    public:
        /// @brief presents this flow coordinator on top of the given one, and remembers it so the back button can return to it
        void PresentFrom(HMUI::FlowCoordinator* parent);
};
