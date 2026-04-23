#include "PCH.h"
#include "KeyItemsManager.h"
#include "KeyItemsUI.h"

namespace KeyItems {

    static void OnMessage(SKSE::MessagingInterface::Message* msg) {
        if (!msg) return;
        switch (msg->type) {
            case SKSE::MessagingInterface::kPostLoad:
                break;

            case SKSE::MessagingInterface::kDataLoaded: {
                spdlog::info("KeyItemsFramework: data loaded.");
                KeyItemsUI::GetSingleton()->RegisterTab();
                break;
            }

            case SKSE::MessagingInterface::kPostLoadGame:
            case SKSE::MessagingInterface::kNewGame:
                KeyItemsManager::GetSingleton()->ScanInventory();
                break;

            default:
                break;
        }
    }

}

SKSEPluginLoad(const SKSE::LoadInterface* a_skse) {
    SKSE::Init(a_skse);
    PluginLogger::Init("KeyItemsFramework", "KeyItemsFramework");
    LOG_INFO("KeyItemsFramework loading.");

    auto* messaging = SKSE::GetMessagingInterface();
    if (!messaging) {
        LOG_ERROR("Failed to get messaging interface.");
        return false;
    }
    messaging->RegisterListener(KeyItems::OnMessage);

    LOG_INFO("KeyItemsFramework loaded.");
    return true;
}