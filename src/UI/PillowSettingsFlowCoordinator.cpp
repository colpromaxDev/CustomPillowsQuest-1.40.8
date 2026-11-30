#include "UI/PillowSettingsFlowCoordinator.hpp"

#include "UnityEngine/GameObject.hpp"
#include "HMUI/ViewController.hpp"

#include "logging.hpp"

DEFINE_TYPE(CustomPillows, PillowSettingsFlowCoordinator);

namespace CustomPillows {
    void PillowSettingsFlowCoordinator::Inject(ConfigViewController* configViewController, TextureSelectionViewController* textureSelectionViewController) {
        INFO("PillowSettingsFlowCoordinator Inject");
        this->configViewController = configViewController;
        this->textureSelectionViewController = textureSelectionViewController;
    }

    void PillowSettingsFlowCoordinator::PresentFrom(HMUI::FlowCoordinator* parent) {
        _parent = parent;
        parent->PresentFlowCoordinator(this, nullptr, HMUI::ViewController::AnimationDirection::Horizontal, false, false);
    }

    void PillowSettingsFlowCoordinator::DidActivate(bool firstActivation, bool addedToHierarchy, bool screenSystemEnabling) {
        INFO("PillowSettingsFlowCoordinator DidActivate (first: {})", firstActivation);
        if (firstActivation) {
            ProvideInitialViewControllers(textureSelectionViewController, nullptr, configViewController, nullptr, nullptr);
            set_showBackButton(true);
            SetTitle("Custom Pillows", HMUI::ViewController::AnimationType::In);
        }

        configViewController->get_gameObject()->SetActive(true);
    }

    void PillowSettingsFlowCoordinator::BackButtonWasPressed(HMUI::ViewController* topViewController) {
        configViewController->get_gameObject()->SetActive(false);
        _parent->DismissFlowCoordinator(this, HMUI::ViewController::AnimationDirection::Horizontal, nullptr, false);
    }
}
