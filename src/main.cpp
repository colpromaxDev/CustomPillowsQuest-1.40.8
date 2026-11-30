#include "config.hpp"
#include "assets.hpp"
#include "static-defines.hpp"

#include "scotland2/shared/loader.hpp"
#include "custom-types/shared/register.hpp"
#include "bsml/shared/BSML.hpp"
#include "bsml/shared/BSMLDataCache.hpp"
#include "lapiz/shared/zenject/Zenjector.hpp"

#include "UI/PillowSettingsFlowCoordinator.hpp"
#include "UI/PillowSettingsGameplaySetupView.hpp"

#include "GlobalNamespace/MultiplayerMenuInstaller.hpp"

#include "Installers/AppInstaller.hpp"
#include "Installers/GameInstaller.hpp"
#include "Installers/MenuInstaller.hpp"
#include "Installers/MultiplayerMenuInstaller.hpp"

#include <ctime>
#include <filesystem>

#include "logging.hpp"

// normally provided by the Scotland2 headers, defined here as a fallback so the exports are always plain C symbols the modloader can find
#ifndef MOD_EXPORT_FUNC
#define MOD_EXPORT_FUNC extern "C" __attribute__((visibility("default")))
#endif

static modloader::ModInfo modInfo{MOD_ID, VERSION, 0};

// Called at the early stages of game loading
MOD_EXPORT_FUNC void setup(CModInfo& info) {
    info.id = MOD_ID;
    info.version = VERSION;
    info.version_long = 0;
    modInfo.assign(info);

    Paper::Logger::RegisterFileContextId(PaperLogger.tag);

    INFO("Setup complete");
}

// Called later on in the game loading, il2cpp is ready by now
MOD_EXPORT_FUNC void late_load() {
    INFO("late_load start");
    il2cpp_functions::Init();

    std::error_code ec;
    std::filesystem::create_directories(IMAGEPATH, ec);
    std::filesystem::create_directories(CONSTELLATIONPATH, ec);

    if (!LoadConfig())
        SaveConfig();

    custom_types::Register::AutoRegister();
    BSML::Init();

    srand(time(NULL));

    auto zenjector = Lapiz::Zenject::Zenjector::Get();

    zenjector->Install<CustomPillows::AppInstaller*>(Lapiz::Zenject::Location::App);
    zenjector->Install<CustomPillows::GameInstaller*>(Lapiz::Zenject::Location::Player);
    zenjector->Install<CustomPillows::MenuInstaller*>(Lapiz::Zenject::Location::Menu);
    zenjector->Install<CustomPillows::MultiplayerMenuInstaller*, GlobalNamespace::MultiplayerMenuInstaller*>();
    INFO("Load Complete");
}

BSML_DATACACHE(arrow) {
    return IncludedAssets::arrow_png;
}

BSML_DATACACHE(gameplaySetupTab) {
    return IncludedAssets::GameplaySetupView_bsml;
}
