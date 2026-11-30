#include "UI/SettingsUpdater.hpp"

#include "bsml/shared/BSML/Components/Settings/BaseSetting.hpp"

#include "logging.hpp"

DEFINE_TYPE(CustomPillows, SettingsUpdater);

namespace CustomPillows {
    void SettingsUpdater::OnEnable() {
        INFO("SettingsUpdater OnEnable");
        try {
            auto settings = GetComponentsInChildren<BSML::BaseSetting*>(true);
            INFO("SettingsUpdater found {} settings", settings.size());

            for (auto setting : settings) {
                if (!setting) continue;
                il2cpp_utils::RunMethod(setting, "ReceiveValue");
            }
        } catch (const std::exception& e) {
            ERROR("SettingsUpdater failed: {}", e.what());
        } catch (...) {
            ERROR("SettingsUpdater failed with an unknown error");
        }
        INFO("SettingsUpdater OnEnable done");
    }
}
