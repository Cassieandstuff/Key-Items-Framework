#pragma once

#include "PCH.h"
#include "SubMenuFramework/SMF_API.h"

namespace KeyItems {

    class KeyItemsUI {
    public:
        static KeyItemsUI* GetSingleton();

        bool RegisterTab();

    private:
        KeyItemsUI() = default;
        ~KeyItemsUI() = default;
        KeyItemsUI(const KeyItemsUI&) = delete;
        KeyItemsUI& operator=(const KeyItemsUI&) = delete;

        static void OnTabSelected();
        static void OnTabDeselected();

        bool tabRegistered_ = false;
    };

}
