#include <Windows.h>

#include <CrashCatch.hpp>
#include <RauchUi/notifications/notifications.h>

#include "midhooks.h"

#include "hooks.hpp"
#include "menu/menu.h"
#include "Engine.h"
#include "features.h"

inline puruproc Puruproc;



namespace
{
    DWORD WINAPI main_thread(LPVOID module)
    {
        const LPTOP_LEVEL_EXCEPTION_FILTER prev_filter = SetUnhandledExceptionFilter(nullptr);
        CrashCatch::initialize();

        if (hooks::install())
        {
            Engine::Get()->SetupConsole();

            midhooks::initialize();

            menu::unload_requested.wait(false);
        }

        int sleeptime = 50;

        if (Globals->Misc.bThirdPerson)
        {
            sleeptime = 1000;
        }

        Puruproc.shutdown();
        midhooks::shutdown();
        Sleep(sleeptime);
        hooks::uninstall();

        SetUnhandledExceptionFilter(prev_filter);
        CrashCatch::shutdown();
        FreeLibraryAndExitThread(static_cast<HMODULE>(module), 0);
    }
}

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID)
{
    if (reason == DLL_PROCESS_ATTACH)
    {
        DisableThreadLibraryCalls(module);

        if (HANDLE thread = CreateThread(nullptr, 0, main_thread, module, 0, nullptr)) CloseHandle(thread);
    }

    return TRUE;
}
