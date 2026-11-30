#pragma once

#include "custom-types/shared/macros.hpp"
#include "lapiz/shared/macros.hpp"
#include "bsml/shared/macros.hpp"
#include "HMUI/ViewController.hpp"
#include "HMUI/TableView.hpp"
#include "beatsaber-hook/shared/utils/typedefs-list.hpp"

#include "CustomTypes/TexturePool.hpp"
#include "CustomTypes/PillowManagers/GlobalPillowManager.hpp"

#include "bsml/shared/BSML/Components/CustomListTableData.hpp"

DECLARE_CLASS_CODEGEN(CustomPillows, TextureSelectionViewController, HMUI::ViewController) {
    DECLARE_INSTANCE_FIELD(TexturePool*, texturePool);
    DECLARE_INSTANCE_FIELD(GlobalPillowManager*, globalPillowManager);
    DECLARE_INSTANCE_FIELD(BSML::CustomListTableData*, inactiveList);
    DECLARE_INSTANCE_FIELD(BSML::CustomListTableData*, activeList);

    // the backing fields _activeTextures / _inactiveTextures are created by the DECLARE_BSML_PROPERTY lines below

    // selected cell of each list (-1 for none), kept up to date through the select-cell events in TextureSelectView.bsml
    DECLARE_INSTANCE_FIELD(int, _selectedActiveIdx);
    DECLARE_INSTANCE_FIELD(int, _selectedInactiveIdx);

    DECLARE_BSML_PROPERTY(ListW<BSML::CustomCellInfo*>, activeTextures);
    DECLARE_BSML_PROPERTY(ListW<BSML::CustomCellInfo*>, inactiveTextures);

    DECLARE_INSTANCE_METHOD(void, ActivateSelected);
    DECLARE_INSTANCE_METHOD(void, DeActivateSelected);
    DECLARE_INSTANCE_METHOD(void, ReloadTextureLists);
    DECLARE_INSTANCE_METHOD(void, ActiveCellSelected, HMUI::TableView* tableView, int index);
    DECLARE_INSTANCE_METHOD(void, InactiveCellSelected, HMUI::TableView* tableView, int index);
    DECLARE_INJECT_METHOD(void, Inject, TexturePool* texturePool, GlobalPillowManager* globalPillowManager);
    DECLARE_OVERRIDE_METHOD_MATCH(void, DidActivate, &HMUI::ViewController::DidActivate, bool firstActivation, bool addedToHierarchy, bool screenSystemEnabling);

    DECLARE_CTOR(ctor);
};
