#include "UI/PillowUI.hpp"

#include "bsml/shared/Helpers/getters.hpp"
#include "bsml/shared/BSML/MenuButtons/MenuButtons.hpp"
#include "bsml/shared/BSML.hpp"

#include "logging.hpp"

DEFINE_TYPE(CustomPillows, PillowUI);

namespace CustomPillows {
    void PillowUI::ctor(GlobalNamespace::MainFlowCoordinator* mainFlowCoordinator, PillowSettingsFlowCoordinator* pillowSettingsFlowCoordinator) {
        INFO("PillowUI ctor");
        _pillowSettingsFlowCoordinator = pillowSettingsFlowCoordinator;
        _mainFlowCoordinator = mainFlowCoordinator;
        _menuButton = BSML::MenuButton::Make_new("Custom Pillows", "Admire your waifus!", std::bind(&PillowUI::ShowFlow, this));
    }

    void PillowUI::ShowFlow() {
        _pillowSettingsFlowCoordinator->PresentFrom(_mainFlowCoordinator->YoungestChildFlowCoordinatorOrSelf());
    }

    void PillowUI::Initialize() {
        INFO("PillowUI Initialize");
        BSML::Register::RegisterMenuButton(_menuButton);
    }

    void PillowUI::Dispose() {
        DEBUG("Dispose");
        BSML::Register::UnRegisterMenuButton(_menuButton);
    }
}
