#pragma once

#include <imgui.h>
#include <string>
#include <atomic>
#include <memory>

#include "havok_math.h"

#include "crc32.h"
#include "xorstr.h"


namespace menu
{
    inline bool open = true;
    inline ImGuiKey toggle_key = ImGuiKey_Insert;
    inline std::atomic_bool unload_requested = false;

    void initialize();
    void render();
    void request_unload();
}

class globals
{
public:
    struct visuals
    {
        bool bSkeletons = true;
        ImVec4 SkeletonRGB = { 1.f, 0.f, 0.f, 1.f };
        ImVec4 pSkeletonRGB = { 1.f, 1.f, 0.f, 1.f };
        ImVec4 vSkeletonRGB = { 0.f, 1.f, 0.f, 1.f };
        bool vSkels = false;
        bool pSkels = false;

        bool bPlayerOutlines = false;
        bool bWeaponOutlines = false;
        bool bOutlineVischeck = false;
        bool bOutlinePencheck = false;
        ImVec4 pOutlineRGB = { 1.f, 1.f, 0.f, 1.f };
        ImVec4 vOutlineRGB = { 0.f, 1.f, 0.f, 1.f };
        ImVec4 pOutlines = { 1.f, 0.f, 0.f, 1.f };
        ImVec4 wOutlines = { 1.f, 0.f, 0.f, 1.f };
        float fOutlineThickness = 1.70f;
        int iOutlineBuffer = 1;

        bool bPlayerInfo = false;

        bool bWorldVisuals = false;
        bool bWIcons = false;
        bool bWOutlines = false;

        bool bFov = false;
        float fEyeFov = 90.0f;
        float fViewmodelFov = 50.0f;

        bool bAspectRatio = false;
        float fAspectRatio = 1.3337f;


        bool bEnableDisplayOptions = false;
        bool bWorldLight = true;
        bool bUnrenderModel = false;
        bool bUnrenderSky = false;
        bool bUnrenderHUD = false;
        bool bNoSmoke = false;
        bool bNoPaint = false;
        bool bNoColourMask = false;
        bool bNoShadows = false;
        bool bBetterLight = false;

        ImVec4 SkyColour = { 0.f, 0.f, 0.f, 1.f };


    } Visuals;

    struct ragebot
    {
        bool bEnable = false;
        int iDelay = 0;

        bool bVaultHelper = false;

    } Ragebot;

    struct misc
    {
        bool bNoClip = false;
        bool bGhosting = true;
        int iGhostDelay = 80;

        bool bRappelFly = false;
        bool bChatSpam = false;
        char cChatMessage[64];
        int iChatType = 1;
        inline static const char* chat_types[] = { "All", "Team" };

        bool bCrashLobby = false;
        bool bFreezeLobby = false;

        bool bForceMovement = false;
        float fMovementSpeed = 5.5f;

        bool bThirdPerson = false;
        float fBackDistance = 1.5f;
        float fTopDistance = 0.3f;
        bool bActivatedThirdPerson;

        bool bVaultTP = false;
        bool bVaultFly = false;
        float fHeight = 10.0f;
        bool bReturn = true;
        int iReturnDelay = 100;

        bool bLongMelee = false;

        bool bFakeDuck = false;

        bool bTest = true;

        bool bSetPosition = false;

        bool bHideViewmodel = false;

        bool bServerSideESP = false;

        bool bFreezePosition = false;

        bool bFakeLag = false;
        int iResetDelay = 80;

        int iMinThrottleDelay = 0;
        int iMaxThrottleDelay = 300;

        bool bSpecTroll = false;

        bool bFreezeModel = false;

        bool bVMSkeleton = false;

        bool bFakeLag2 = false;

        bool bAntiIsreal = false;

    } Misc;


    struct glow
    {
        bool bEnable1 = false;
        bool bEnable2 = false;
        ImVec4 Colour1 = ImVec4(38.f / 255.f, 36.f / 255.f, 149.f / 255.f, 1.f);
        ImVec4 Colour2 = ImVec4(0.f, 102.f / 255.f, 1.f, 1.f);
        float fRange1 = 1.f;
        float fRange2 = 1.f;
        float fWidth1 = 0.15f;
        float fWidth2 = 0.15f;
        int iFalloff1 = 9;
        int iFalloff2 = 9;
        float fDensity1 = 0.15f;
        float fDensity2 = 0.15f;
        float fAmmount1 = 0.18f;
        float fAmmount2 = 0.18f;
    } Glow;

    struct keys
    {
        ImGuiKey GhostingKey = ImGuiKey_C;
        ImGuiKey ThirdPersonkey = ImGuiKey_H;
        ImGuiKey VaultTPkey = ImGuiKey_X;
        ImGuiKey VaultFlyKey = ImGuiKey_L;
        ImGuiKey RappelFlykey = ImGuiKey_F;
        ImGuiKey FakeDuckkey = ImGuiKey_J;

    } Keys;

    struct testing
    {
        int iRappelType = 0;
        inline static const char* rappel_type[]
        {
            "1",
            "2",
            "3",
            "4",
            "5",
            "6",
            "7",
            "8",
            "9",
            "10",
        };

    } Testing;

};



inline std::unique_ptr<globals> Globals = std::make_unique<globals>();