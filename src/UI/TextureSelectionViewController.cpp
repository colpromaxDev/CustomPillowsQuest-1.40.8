#include "UI/TextureSelectionViewController.hpp"
#include "config.hpp"
#include "assets.hpp"

#include "bsml/shared/BSML.hpp"
#include "bsml/shared/Helpers/utilities.hpp"

#include <algorithm>

#include "logging.hpp"

DEFINE_TYPE(CustomPillows, TextureSelectionViewController);

using namespace UnityEngine;
using namespace UnityEngine::UI;

namespace CustomPillows {
    void TextureSelectionViewController::ctor() {
        INFO("TextureSelectionViewController ctor");
        _selectedActiveIdx = -1;
        _selectedInactiveIdx = -1;
    }

    void TextureSelectionViewController::Inject(TexturePool* texturePool, GlobalPillowManager* globalPillowManager) {
        INFO("TextureSelectionViewController Inject");
        this->texturePool = texturePool;
        this->globalPillowManager = globalPillowManager;
    }

    void TextureSelectionViewController::DidActivate(bool firstActivation, bool addedToHierarchy, bool screenSystemEnabling) {
        INFO("TextureSelectionViewController DidActivate (first: {})", firstActivation);
        if (firstActivation) {
            auto activeTextureList = get_activeTextures();
            auto inactiveTextureList = get_inactiveTextures();

            for (const auto& name : texturePool->get_activeNames()) {
                auto sprite = BSML::Utilities::LoadSpriteFromTexture(texturePool->GetTexture(name));
                activeTextureList->Add(BSML::CustomCellInfo::construct(StringW(name), nullptr, sprite));
            }

            for (const auto& name : texturePool->get_inactiveNames()) {
                auto sprite = BSML::Utilities::LoadSpriteFromTexture(texturePool->GetTexture(name));
                inactiveTextureList->Add(BSML::CustomCellInfo::construct(StringW(name), nullptr, sprite));
            }

            INFO("TextureSelectionViewController parsing");
            BSML::parse_and_construct(IncludedAssets::TextureSelectView_bsml, get_transform(), this);
            INFO("TextureSelectionViewController parsed");
            ReloadTextureLists();
        }
    }

    void TextureSelectionViewController::ActiveCellSelected(HMUI::TableView* tableView, int index) {
        _selectedActiveIdx = index;
    }

    void TextureSelectionViewController::InactiveCellSelected(HMUI::TableView* tableView, int index) {
        _selectedInactiveIdx = index;
    }

    void TextureSelectionViewController::ActivateSelected() {
        INFO("Activating texture");
        auto inactiveTextureList = get_inactiveTextures();
        int selectedIndex = _selectedInactiveIdx;
        if (selectedIndex < 0 || selectedIndex >= inactiveTextureList.size()) return;

        auto activeTextureList = get_activeTextures();

        auto entry = inactiveTextureList[selectedIndex];
        auto name = static_cast<std::string>(entry->text);

        //swap em
        activeTextureList->Add(entry);
        inactiveTextureList->Remove(entry);

        texturePool->ActivateTexture(name);
        DEBUG("Adding {} to config", name);
        config.lastActiveTextures.push_back(name);
        SaveConfig();

        ReloadTextureLists();
        globalPillowManager->Shuffle();
    }

    void TextureSelectionViewController::DeActivateSelected() {
        INFO("Deactivating texture");
        auto activeTextureList = get_activeTextures();
        int selectedIndex = _selectedActiveIdx;
        if (selectedIndex < 0 || selectedIndex >= activeTextureList.size()) return;

        auto inactiveTextureList = get_inactiveTextures();

        auto entry = activeTextureList[selectedIndex];
        auto name = static_cast<std::string>(entry->text);

        //swap em
        inactiveTextureList->Add(entry);
        activeTextureList->Remove(entry);

        texturePool->DeactivateTexture(name);

        auto itr = std::find(config.lastActiveTextures.begin(), config.lastActiveTextures.end(), name);
        DEBUG("Removing {} from config", name);
        if (itr != config.lastActiveTextures.end()) {
            config.lastActiveTextures.erase(itr);
        }
        SaveConfig();

        ReloadTextureLists();
        globalPillowManager->Shuffle();
    }

    ListW<BSML::CustomCellInfo*> TextureSelectionViewController::get_activeTextures() {
        if (!_activeTextures) {
            _activeTextures = ListW<BSML::CustomCellInfo*>::New();
        }
        return _activeTextures;
    }

    ListW<BSML::CustomCellInfo*> TextureSelectionViewController::get_inactiveTextures() {
        if (!_inactiveTextures) {
            _inactiveTextures = ListW<BSML::CustomCellInfo*>::New();
        }
        return _inactiveTextures;
    }

    void TextureSelectionViewController::set_activeTextures(ListW<BSML::CustomCellInfo*> value) {
        _activeTextures = value;
    }

    void TextureSelectionViewController::set_inactiveTextures(ListW<BSML::CustomCellInfo*> value) {
        _inactiveTextures = value;
    }

    void TextureSelectionViewController::ReloadTextureLists() {
        INFO("Reloading texture lists");
        _selectedActiveIdx = -1;
        _selectedInactiveIdx = -1;

        DEBUG("Inactive");
        inactiveList->tableView->ClearSelection();
        inactiveList->tableView->ReloadDataKeepingPosition();

        DEBUG("Active");
        activeList->tableView->ClearSelection();
        activeList->tableView->ReloadDataKeepingPosition();

        DEBUG("Reloaded texture lists");
    }
}
