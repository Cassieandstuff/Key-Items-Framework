#include "KeyItemsUI.h"
#include "KeyItemsManager.h"

namespace KeyItems {

    KeyItemsUI* KeyItemsUI::GetSingleton() {
        static KeyItemsUI singleton;
        return &singleton;
    }

    bool KeyItemsUI::RegisterTab() {
        SubMenuFramework::TabRegistration tab;
        tab.name = "Key Items";
        tab.priority = 10;
        tab.htmlPath = "KeyItems/keyitems.html";
        tab.onSelected = OnTabSelected;
        tab.onDeselected = OnTabDeselected;

        if (!SubMenuFramework::RegisterTab(tab)) {
            spdlog::error("KeyItemsFramework: Failed to register tab with SMF.");
            return false;
        }

        spdlog::info("KeyItemsFramework: Tab registered with SMF.");
        tabRegistered_ = true;
        return true;
    }

    void KeyItemsUI::OnTabSelected() {
        spdlog::debug("KeyItemsFramework: Tab selected.");
        auto* mgr = KeyItemsManager::GetSingleton();
        mgr->ScanInventory();

        auto json = mgr->GetItemsAsJSON();
        SubMenuFramework::SendToActiveTab("KIF_SetItems", json.c_str());
        spdlog::debug("KeyItemsFramework: Sent {} items to view.", mgr->GetItems().size());
    }

    void KeyItemsUI::OnTabDeselected() {
        spdlog::debug("KeyItemsFramework: Tab deselected.");
    }

}
