#include "UI/ConfigViewController.hpp"
#include "config.hpp"
#include "assets.hpp"

#include "bsml/shared/BSML.hpp"
#include "bsml/shared/BSML/Components/Settings/BaseSetting.hpp"

#include "logging.hpp"

DEFINE_TYPE(CustomPillows, ConfigViewController);

namespace CustomPillows {
    void ConfigViewController::ctor() {
        INFO("ConfigViewController ctor");
        constellationNames = ListW<StringW>::New();
    }

    void ConfigViewController::Inject(GlobalPillowManager* globalPillowManager) {
        INFO("ConfigViewController Inject");
        this->globalPillowManager = globalPillowManager;
        auto constellationNamesVector = globalPillowManager->get_constellationNames();
        constellationNames->EnsureCapacity(constellationNamesVector.size());

        for (auto& name : constellationNamesVector) {
            constellationNames->Add(StringW(name));
        }
    }

    void ConfigViewController::DidActivate(bool firstActivation, bool addedToHierarchy, bool screenSystemEnabling) {
        INFO("ConfigViewController DidActivate (first: {})", firstActivation);
        if (firstActivation) {
            BSML::parse_and_construct(IncludedAssets::ConfigView_bsml, get_transform(), this);
            INFO("ConfigViewController parsed");
        } else {
            UpdateOptions();
        }
    }

    bool ConfigViewController::get_Enabled() {
        DEBUG("ConfigViewController get_Enabled"); return config.enabled; }
    void ConfigViewController::set_Enabled(bool value) {
        INFO("ConfigViewController set_Enabled {}", value);
        globalPillowManager->Hide(!value);

        config.enabled = value;
        SaveConfig();
    }

    bool ConfigViewController::get_keepInLevel() { return config.keepInLevel; }
    void ConfigViewController::set_keepInLevel(bool value) {
        config.keepInLevel = value;
        SaveConfig();
    }

    bool ConfigViewController::get_keepInMulti() { return config.keepInMulti; }
    void ConfigViewController::set_keepInMulti(bool value) {
        config.keepInMulti = value;
        SaveConfig();
    }

    ListW<StringW> ConfigViewController::get_constellation_options() {
        INFO("ConfigViewController get_constellation_options");
        return constellationNames;
    }

    void ConfigViewController::set_constellation_options(ListW<StringW> value) {
        constellationNames = value;
    }

    StringW ConfigViewController::get_constellation() {
        INFO("ConfigViewController get_constellation");
        return StringW(globalPillowManager->get_currentConstellation().get_name());
    }

    void ConfigViewController::set_constellation(StringW value) {
        INFO("ConfigViewController set_constellation");
        if (!value) return;
        config.lastActiveConstellation = static_cast<std::string>(value);
        globalPillowManager->SetConstellation(config.lastActiveConstellation);

        SaveConfig();
    }

    void ConfigViewController::NextConstellation() {
        INFO("ConfigViewController NextConstellation");
        if (globalPillowManager) globalPillowManager->CycleConstellation(1);
    }

    void ConfigViewController::PreviousConstellation() {
        INFO("ConfigViewController PreviousConstellation");
        if (globalPillowManager) globalPillowManager->CycleConstellation(-1);
    }

    void ConfigViewController::Shuffle() {
        DEBUG("Shuffle");
        if (config.enabled && globalPillowManager)
            globalPillowManager->Shuffle();
    }

    void ConfigViewController::UpdateOptions() {
        try {
            auto settings = GetComponentsInChildren<BSML::BaseSetting*>(true);

            for (auto setting : settings) {
                if (!setting) continue;
                il2cpp_utils::RunMethod(setting, "ReceiveValue");
            }
        } catch (const std::exception& e) {
            ERROR("UpdateOptions failed: {}", e.what());
        } catch (...) {
            ERROR("UpdateOptions failed with an unknown error");
        }
    }
}
