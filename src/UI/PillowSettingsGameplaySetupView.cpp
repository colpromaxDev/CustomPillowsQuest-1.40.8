#include "UI/PillowSettingsGameplaySetupView.hpp"
#include "UI/SettingsUpdater.hpp"
#include "config.hpp"
#include "assets.hpp"

#include "UnityEngine/GameObject.hpp"
#include "bsml/shared/BSML.hpp"

#include "logging.hpp"

DEFINE_TYPE(CustomPillows, PillowSettingsGameplaySetupView);

namespace CustomPillows {
    void PillowSettingsGameplaySetupView::ctor() {
        INFO("GameplaySetupView ctor");
        constellationNames = ListW<StringW>::New();
    }

    void PillowSettingsGameplaySetupView::Initialize() {
        INFO("GameplaySetupView Initialize");
        BSML::Register::RegisterGameplaySetupTab("Custom Pillows", MOD_ID "_gameplaySetupTab", this);
        INFO("GameplaySetupView tab registered");
    }

    void PillowSettingsGameplaySetupView::Dispose() {
        BSML::Register::UnRegisterGameplaySetupTab("Custom Pillows");
    }

    void PillowSettingsGameplaySetupView::PostParse() {
        INFO("GameplaySetupView PostParse");
        root->get_gameObject()->AddComponent<SettingsUpdater*>();
        INFO("GameplaySetupView PostParse done");
    }

    void PillowSettingsGameplaySetupView::Inject(GlobalNamespace::MainFlowCoordinator* mainFlowCoordinator, PillowSettingsFlowCoordinator* pillowSettingsFlowCoordinator, GlobalPillowManager* globalPillowManager) {
        INFO("GameplaySetupView Inject");
        this->mainFlowCoordinator = mainFlowCoordinator;
        this->pillowSettingsFlowCoordinator = pillowSettingsFlowCoordinator;
        this->globalPillowManager = globalPillowManager;
        auto constellationNamesVector = globalPillowManager->get_constellationNames();
        constellationNames->EnsureCapacity(constellationNamesVector.size());

        for (auto& name : constellationNamesVector) {
            constellationNames->Add(StringW(name));
        }
    }

    void PillowSettingsGameplaySetupView::OpenSettings() {
        INFO("GameplaySetupView OpenSettings");
        pillowSettingsFlowCoordinator->PresentFrom(mainFlowCoordinator->YoungestChildFlowCoordinatorOrSelf());
    }

    bool PillowSettingsGameplaySetupView::get_Enabled() {
        DEBUG("GameplaySetupView get_Enabled"); return config.enabled; }
    void PillowSettingsGameplaySetupView::set_Enabled(bool value) {
        INFO("GameplaySetupView set_Enabled {}", value);
        globalPillowManager->Hide(!value);

        config.enabled = value;
        SaveConfig();
    }

    bool PillowSettingsGameplaySetupView::get_keepInLevel() {
        DEBUG("GameplaySetupView get_keepInLevel"); return config.keepInLevel; }
    void PillowSettingsGameplaySetupView::set_keepInLevel(bool value) {
        INFO("GameplaySetupView set_keepInLevel {}", value);
        config.keepInLevel = value;
        SaveConfig();
    }

    bool PillowSettingsGameplaySetupView::get_keepInMulti() {
        DEBUG("GameplaySetupView get_keepInMulti"); return config.keepInMulti; }
    void PillowSettingsGameplaySetupView::set_keepInMulti(bool value) {
        INFO("GameplaySetupView set_keepInMulti {}", value);
        config.keepInMulti = value;
        SaveConfig();
    }

    ListW<StringW> PillowSettingsGameplaySetupView::get_constellation_options() {
        INFO("GameplaySetupView get_constellation_options");
        return constellationNames;
    }

    void PillowSettingsGameplaySetupView::set_constellation_options(ListW<StringW> value) {
        constellationNames = value;
    }

    StringW PillowSettingsGameplaySetupView::get_constellation() {
        INFO("GameplaySetupView get_constellation");
        return StringW(globalPillowManager->get_currentConstellation().get_name());
    }

    void PillowSettingsGameplaySetupView::set_constellation(StringW value) {
        INFO("GameplaySetupView set_constellation");
        if (!value) return;
        config.lastActiveConstellation = static_cast<std::string>(value);
        globalPillowManager->SetConstellation(config.lastActiveConstellation);

        SaveConfig();
    }

    void PillowSettingsGameplaySetupView::NextConstellation() {
        INFO("PillowSettingsGameplaySetupView NextConstellation");
        if (globalPillowManager) globalPillowManager->CycleConstellation(1);
    }

    void PillowSettingsGameplaySetupView::PreviousConstellation() {
        INFO("PillowSettingsGameplaySetupView PreviousConstellation");
        if (globalPillowManager) globalPillowManager->CycleConstellation(-1);
    }

    void PillowSettingsGameplaySetupView::Shuffle() {
        INFO("GameplaySetupView Shuffle");
        if (config.enabled && globalPillowManager)
            globalPillowManager->Shuffle();
    }
}
