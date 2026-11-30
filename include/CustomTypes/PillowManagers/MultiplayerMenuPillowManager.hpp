#pragma once

#include "custom-types/shared/macros.hpp"
#include "lapiz/shared/macros.hpp"
#include "System/Object.hpp"
#include "Zenject/IInitializable.hpp"
#include "Zenject/DiContainer.hpp"
#include "GlobalNamespace/LobbyGameStateModel.hpp"

#include "CustomTypes/PillowManagers/GlobalPillowManager.hpp"

DECLARE_CLASS_CODEGEN_INTERFACES(CustomPillows, MultiplayerMenuPillowManager, System::Object, ::Zenject::IInitializable*) {
    DECLARE_INSTANCE_FIELD_PRIVATE(GlobalPillowManager*, _globalPillowManager);
    DECLARE_INSTANCE_FIELD_PRIVATE(::GlobalNamespace::LobbyGameStateModel*, _lobbyGameStateModel);

    DECLARE_CTOR(ctor, ::Zenject::DiContainer* container, GlobalPillowManager* globalPillowManager);

    DECLARE_INSTANCE_METHOD(void, MultiplayerGameStateDidChangeEvent, GlobalNamespace::MultiplayerGameState newGameState);
    DECLARE_OVERRIDE_METHOD_MATCH(void, Initialize, &::Zenject::IInitializable::Initialize);
};
