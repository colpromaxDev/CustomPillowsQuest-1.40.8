#pragma once

#include "custom-types/shared/macros.hpp"
#include "lapiz/shared/macros.hpp"
#include "UnityEngine/MonoBehaviour.hpp"
#include "Zenject/IInitializable.hpp"
#include "beatsaber-hook/shared/utils/typedefs-list.hpp"

#include "CustomTypes/AssetManager.hpp"
#include "CustomTypes/Pile.hpp"
#include "Constellation.hpp"

#include <string>
#include <string_view>
#include <vector>

DECLARE_CLASS_CODEGEN_INTERFACES(CustomPillows, GlobalPillowManager, UnityEngine::MonoBehaviour, ::Zenject::IInitializable*) {
    DECLARE_INJECT_METHOD(void, Inject, AssetManager* assetManager);
    DECLARE_INSTANCE_METHOD(void, PostPillowLoad);
    DECLARE_OVERRIDE_METHOD_MATCH(void, Initialize, &::Zenject::IInitializable::Initialize);

    DECLARE_INSTANCE_FIELD(bool, isHidden);
    DECLARE_INSTANCE_FIELD(AssetManager*, assetManager);
    DECLARE_INSTANCE_FIELD(ListW<Pile*>, currentPiles);

    DECLARE_CTOR(ctor);

    public:
        void SetConstellation(int index);
        void SetConstellation(std::string_view name);
        void SetConstellation(const Constellation& constellation);
        /** @brief Hide all pillows dependent on parameter */
        void Hide(bool doHide = true);
        /** @brief Show all pillows dependent on parameter */
        void Show(bool doShow = true);
        void Shuffle();
        /// @brief switches to the next (direction 1) or previous (direction -1) constellation, wrapping around, and saves the choice
        void CycleConstellation(int direction);

        const Constellation& get_currentConstellation();
        std::vector<std::string> get_constellationNames();
    private:
        std::vector<Constellation> constellations;
        Constellation currentConstellation;
};
