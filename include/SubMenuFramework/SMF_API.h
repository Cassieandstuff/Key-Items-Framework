#pragma once

/*
 * Sub-Menu Framework — Public API
 *
 * Copy this header into your own SKSE plugin project to register sub-tabs
 * in the Journal Menu's Player Info replacement view.
 *
 * Call SubMenuFramework::RegisterTab() during or after kDataLoaded.
 */

#include <cstdint>
#include <string>

#include <Windows.h>

namespace SubMenuFramework {

    using OnTabSelectedCallback = void (*)();
    using OnTabDeselectedCallback = void (*)();

    struct TabRegistration {
        const char*             name       = nullptr;
        int32_t                 priority   = 0;
        const char*             htmlPath   = nullptr;
        OnTabSelectedCallback   onSelected   = nullptr;
        OnTabDeselectedCallback onDeselected = nullptr;
    };

    using RegisterTabFn      = bool (*)(const TabRegistration*);
    using SendToTabFn        = void (*)(const char* functionName, const char* argument);
    using RegisterListenerFn = void (*)(const char* functionName, void (*callback)(const char*));

    [[nodiscard]] inline bool RegisterTab(const TabRegistration& tab) {
        auto handle = GetModuleHandle(L"SubMenuFramework.dll");
        if (!handle) return false;

        auto fn = reinterpret_cast<RegisterTabFn>(GetProcAddress(handle, "SMF_RegisterTab"));
        if (!fn) return false;

        return fn(&tab);
    }

    inline void SendToActiveTab(const char* functionName, const char* argument) {
        auto handle = GetModuleHandle(L"SubMenuFramework.dll");
        if (!handle) return;

        auto fn = reinterpret_cast<SendToTabFn>(GetProcAddress(handle, "SMF_SendToActiveTab"));
        if (!fn) return;

        fn(functionName, argument);
    }

    // Register a JS interop listener on SMF's master PrismaUI view.
    // callback(argument) is invoked when the active tab's iframe calls
    // window.__interop(functionName, argument).
    // Must be called after SMF's PrismaUI view is ready (kDataLoaded or later).
    inline void RegisterListener(const char* functionName, void (*callback)(const char*)) {
        auto handle = GetModuleHandle(L"SubMenuFramework.dll");
        if (!handle) return;

        auto fn = reinterpret_cast<RegisterListenerFn>(
            GetProcAddress(handle, "SMF_RegisterListener"));
        if (!fn) return;

        fn(functionName, callback);
    }

}
