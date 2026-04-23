#pragma once

#include "PCH.h"

namespace KeyItems {

    struct KeyItemData {
        RE::FormID    formId = 0;
        std::string   name;
        std::string   description;
        std::string   icon;
        std::int32_t  quantity = 0;
        std::string   pluginName;
    };

    class KeyItemsManager {
    public:
        static KeyItemsManager* GetSingleton();

        void ScanInventory();

        const std::vector<KeyItemData>& GetItems() const { return items_; }
        bool HasItems() const { return !items_.empty(); }

        std::string GetItemsAsJSON() const;

    private:
        KeyItemsManager() = default;
        ~KeyItemsManager() = default;
        KeyItemsManager(const KeyItemsManager&) = delete;
        KeyItemsManager& operator=(const KeyItemsManager&) = delete;

        RE::BGSKeyword* ResolveKeyword();

        std::vector<KeyItemData> items_;
        RE::BGSKeyword* keyword_ = nullptr;

        static constexpr const char* kKeywordEditorId = "KIF_KeyItem";
    };

}
