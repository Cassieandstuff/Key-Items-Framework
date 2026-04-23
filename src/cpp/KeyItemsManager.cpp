#include "KeyItemsManager.h"

namespace KeyItems {

    KeyItemsManager* KeyItemsManager::GetSingleton() {
        static KeyItemsManager singleton;
        return &singleton;
    }

    RE::BGSKeyword* KeyItemsManager::ResolveKeyword() {
        if (keyword_) return keyword_;

        auto* dataHandler = RE::TESDataHandler::GetSingleton();
        if (!dataHandler) return nullptr;

        auto& keywords = dataHandler->GetFormArray<RE::BGSKeyword>();
        for (auto* form : keywords) {
            if (form && form->GetFormEditorID() == std::string_view(kKeywordEditorId)) {
                keyword_ = form;
                spdlog::info("KeyItemsFramework: Found keyword '{}' (FormID: {:08X})", kKeywordEditorId, form->GetFormID());
                return keyword_;
            }
        }

        spdlog::warn("KeyItemsFramework: Keyword '{}' not found. No key items will be detected.", kKeywordEditorId);
        return nullptr;
    }

    void KeyItemsManager::ScanInventory() {
        items_.clear();

        auto* player = RE::PlayerCharacter::GetSingleton();
        if (!player) return;

        auto* keyword = ResolveKeyword();

        auto inv = player->GetInventory();
        for (auto& [form, data] : inv) {
            if (!form || data.second->IsQuestObject()) continue;

            bool isKeyItem = false;

            if (keyword) {
                auto* keywordForm = form->As<RE::BGSKeywordForm>();
                if (keywordForm && keywordForm->HasKeyword(keyword)) {
                    isKeyItem = true;
                }
            }

            if (!isKeyItem) continue;

            KeyItemData item;
            item.formId = form->GetFormID();
            item.name = form->GetName();
            item.quantity = data.first;

            auto* file = form->GetFile(0);
            if (file) {
                item.pluginName = file->GetFilename();
            }

            item.icon = "icons/fallback.png";
            item.description = "";

            spdlog::debug("KeyItemsFramework: Found key item '{}' (FormID: {:08X}, qty: {})",
                item.name, item.formId, item.quantity);

            items_.push_back(std::move(item));
        }

        spdlog::info("KeyItemsFramework: Inventory scan complete. {} key item(s) found.", items_.size());
    }

    std::string KeyItemsManager::GetItemsAsJSON() const {
        std::string json = "[";
        for (std::size_t i = 0; i < items_.size(); ++i) {
            if (i > 0) json += ",";

            auto escapeName = items_[i].name;
            auto escapeDesc = items_[i].description;
            for (auto* str : { &escapeName, &escapeDesc }) {
                std::string result;
                for (char c : *str) {
                    if (c == '"') result += "\\\"";
                    else if (c == '\\') result += "\\\\";
                    else result += c;
                }
                *str = result;
            }

            json += std::format(
                R"({{"formId":"0x{:08X}","name":"{}","description":"{}","icon":"{}","quantity":{}}})",
                items_[i].formId,
                escapeName,
                escapeDesc,
                items_[i].icon,
                items_[i].quantity
            );
        }
        json += "]";
        return json;
    }

}
