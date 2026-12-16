#include "menu.h"

#include <RauchUi/RauchUi.h>

#include <string>

#include "features.h"


namespace
{
    auto visuals_tab() -> void
    {
        RauchUi::Column([]
            {
                RauchUi::Panel(XOR("Player Skeletons"), []
                    {
                        RauchUi::Checkbox(XOR("Enable"), Globals->Visuals.bSkeletons,
                            Globals->Visuals.SkeletonRGB, RauchUi::Gear([]
                                {
                                    RauchUi::Checkbox(XOR("VisCheck"), Globals->Visuals.vSkels, Globals->Visuals.vSkeletonRGB);
                                    RauchUi::Checkbox(XOR("PenCheck"), Globals->Visuals.pSkels, Globals->Visuals.pSkeletonRGB);
                                }));
                    });

                RauchUi::Panel(XOR("Player Info"), []
                    {
                        RauchUi::Checkbox(XOR("Enable"), Globals->Visuals.bPlayerInfo);
                    });
            });

        RauchUi::Column([]
            {
                RauchUi::Panel(XOR("Outlines"), []
                    {
                        RauchUi::Checkbox(XOR("Enable"), Globals->Visuals.bPlayerOutlines, Globals->Visuals.pOutlines, RauchUi::Gear([]
                            {
                                RauchUi::Checkbox(XOR("Vischeck"), Globals->Visuals.bOutlineVischeck);
                            }));
                        RauchUi::Separator(XOR("Outline Modifications"));
                        RauchUi::Slider(XOR("Thickness"), Globals->Visuals.fOutlineThickness, 0.0f, 10.0f);
                        RauchUi::Slider(XOR("Buffer"), Globals->Visuals.iOutlineBuffer, 0, 5);
                    });

                RauchUi::Panel(XOR("World Visuals"), []
                    {
                        RauchUi::Checkbox(XOR("Enable"), Globals->Visuals.bWorldVisuals);

                        if (Globals->Visuals.bWorldVisuals == true)
                        {
                            RauchUi::Checkbox(XOR("Icon"), Globals->Visuals.bWIcons);
                            RauchUi::Checkbox(XOR("Outline"), Globals->Visuals.bWOutlines);
                        }
                    });
            });

    }

    auto local_tab() -> void
    {
        RauchUi::Column([]
            {
                RauchUi::Panel(XOR("FOV"), []
                    {
                        RauchUi::Checkbox(XOR("Enable"), Globals->Visuals.bFov);

                        if (Globals->Visuals.bFov == true)
                        {
                            RauchUi::Separator(XOR("Custom FOV"));

                            RauchUi::Slider(XOR("Eye FOV"), Globals->Visuals.fEyeFov, 10.0f, 160.0f);
                            RauchUi::Slider(XOR("Viewmodel FOV"), Globals->Visuals.fViewmodelFov, 10.0f, 160.0f);
                        }
                    });

                RauchUi::Panel(XOR("Third Person"), []
                    {
                        RauchUi::Checkbox(XOR("Enable"), Globals->Misc.bThirdPerson, RauchUi::Gear([]
                            {
                                RauchUi::Keybind(XOR("Keybind"), Globals->Keys.ThirdPersonkey);
                            }));

                        if (Globals->Misc.bThirdPerson == true)
                        {
                            RauchUi::Separator(XOR("Distance From Player"));
                            RauchUi::Slider(XOR("Back Distance"), Globals->Misc.fBackDistance, 0.1, 3.0f);
                            RauchUi::Slider(XOR("Top Distance"), Globals->Misc.fTopDistance, 0.1, 1.0f);
                        }
                    });

                RauchUi::Panel("Viewmodel", []
                    {
                        RauchUi::Checkbox(XOR("Hide Viewmodel"), Globals->Misc.bHideViewmodel);
                        RauchUi::Checkbox(XOR("Show Viewmodel Skeleton"), Globals->Misc.bVMSkeleton);
                    });
            });

        RauchUi::Column([]
            {
                RauchUi::Panel(XOR("AspectRatio"), []
                    {
                        RauchUi::Checkbox(XOR("Enable"), Globals->Visuals.bAspectRatio);

                        if (Globals->Visuals.bAspectRatio == true)
                        {
                            RauchUi::Separator(XOR("Custom Aspect Ratio"));

                            RauchUi::Slider(XOR("Aspect Ratio"), Globals->Visuals.fAspectRatio, 0.1f, 3.0f);
                        }
                    });

                RauchUi::Panel(XOR("Display Options"), []
                    {
                        RauchUi::Checkbox(XOR("Enable"), Globals->Visuals.bEnableDisplayOptions);

                        if (Globals->Visuals.bEnableDisplayOptions == true)
                        {
                            RauchUi::Checkbox(XOR("World Light"), Globals->Visuals.bWorldLight);
                            RauchUi::Checkbox(XOR("Better Light"), Globals->Visuals.bBetterLight);
                            RauchUi::Checkbox(XOR("Unrender Model"), Globals->Visuals.bUnrenderModel);
                            RauchUi::Checkbox(XOR("Unrender Sky"), Globals->Visuals.bUnrenderSky);
                            RauchUi::Checkbox(XOR("Unrender HUD"), Globals->Visuals.bUnrenderHUD);
                            RauchUi::Checkbox(XOR("Unrender Smoke"), Globals->Visuals.bNoSmoke);
                            RauchUi::Checkbox(XOR("Unrender Pain"), Globals->Visuals.bNoPaint);
                            RauchUi::Checkbox(XOR("Unrender ColourMask"), Globals->Visuals.bNoColourMask);
                            RauchUi::Checkbox(XOR("Unrender Shadows"), Globals->Visuals.bNoShadows);

                            if (Globals->Visuals.bUnrenderSky == true)
                            {
                                RauchUi::ColorPicker(XOR("Sky Colour"), Globals->Visuals.SkyColour);
                            }
                        }
                    });
            });
    }

    auto glow_tab() -> void
    {
        RauchUi::Column([]
            {
                RauchUi::Panel(XOR("Local Player, Weapons, & Gadgets"), []
                    {
                        RauchUi::Checkbox(XOR("Enable"), Globals->Glow.bEnable1);

                        if (Globals->Glow.bEnable1 == true)
                        {
                            RauchUi::ColorPicker("Glow Colour", Globals->Glow.Colour1);
                            RauchUi::Separator("Glow Settings");
                            RauchUi::Slider("Range", Globals->Glow.fRange1, -10.f, 10.f, "%.2f");
                            RauchUi::Slider("Width", Globals->Glow.fWidth1, 0.0f, 5.f, "%.2f");
                            RauchUi::Slider("Falloff", Globals->Glow.iFalloff1, 0, 25);
                            RauchUi::Slider("Density", Globals->Glow.fDensity1, 0.0f, 5.f, "%.2f");
                            RauchUi::Slider("Ammount", Globals->Glow.fAmmount1, 0.0f, 5.f, "%.2f");
                        }


                    });
            });

        RauchUi::Column([]
            {
                RauchUi::Panel(XOR("Enemies"), []
                    {
                        RauchUi::Checkbox(XOR("Enable"), Globals->Glow.bEnable2);

                        if (Globals->Glow.bEnable2 == true)
                        {
                            RauchUi::ColorPicker("Glow Colour", Globals->Glow.Colour2);
                            RauchUi::Separator("Glow Settings");
                            RauchUi::Slider("Range", Globals->Glow.fRange2, -10.f, 10.f, "%.2f");
                            RauchUi::Slider("Width", Globals->Glow.fWidth2, 0.0f, 5.f, "%.2f");
                            RauchUi::Slider("Falloff", Globals->Glow.iFalloff2, 0, 100);
                            RauchUi::Slider("Density", Globals->Glow.fDensity2, 0.0f, 5.f, "%.2f");
                            RauchUi::Slider("Ammount", Globals->Glow.fAmmount2, 0.0f, 5.f, "%.2f");
                        }
                    });
            });
    }

    auto misc_tab() -> void
    {
        RauchUi::Column([]
            {
                RauchUi::Panel(XOR("Ghosting"), []
                    {
                        RauchUi::Checkbox(XOR("Enable"), Globals->Misc.bGhosting, RauchUi::Gear([]
                            {
                                RauchUi::Keybind(XOR("Key"), Globals->Keys.GhostingKey);
                            }));

                        if (Globals->Misc.bGhosting == true)
                        {
                            RauchUi::Separator(XOR("Time Between Reset"));
                            RauchUi::Slider(XOR("Delay"), Globals->Misc.iGhostDelay, 10, 120);
                        }
                    });

                RauchUi::Panel(XOR("Force Movement"), []
                    {
                        RauchUi::Checkbox(XOR("Enable"), Globals->Misc.bForceMovement);


                        if (Globals->Misc.bForceMovement == true)
                        {
                            RauchUi::Separator(XOR("Movement Speed"));
                            RauchUi::Slider(XOR("Speed"), Globals->Misc.fMovementSpeed, 0.0f, 10.0f);
                        }
                    });

                RauchUi::Panel(XOR("Fake Duck"), []
                    {
                        RauchUi::Checkbox(XOR("Enable"), Globals->Misc.bFakeDuck, RauchUi::Gear([]
                            {
                                RauchUi::Keybind(XOR("Key"), Globals->Keys.FakeDuckkey);
                            }));
                    });

                RauchUi::Panel(XOR("Chat Spam"), []
                    {
                        RauchUi::Checkbox(XOR("Enable"), Globals->Misc.bChatSpam, RauchUi::Gear([]
                            {
                                RauchUi::TextBox(XOR("Message"), Globals->Misc.cChatMessage, XOR("Enter Desired Text Here"));
                                RauchUi::Dropdown(XOR("Chat Type"), Globals->Misc.iChatType, Globals->Misc.chat_types);

                                
                            }));
                    });
            });

        RauchUi::Column([]
            {
                RauchUi::Panel(XOR("Exploits"), []
                    {
                        RauchUi::Checkbox(XOR("Crash Lobby"), Globals->Misc.bCrashLobby);
                        RauchUi::Checkbox(XOR("Server Side ESP"), Globals->Misc.bServerSideESP);
                        RauchUi::Checkbox(XOR("FakeLag 2"), Globals->Misc.bFakeLag2);
                        RauchUi::Checkbox(XOR("FakeLag"), Globals->Misc.bFakeLag);

                        if (Globals->Misc.bFakeLag == true)
                        {
                            RauchUi::Checkbox(XOR("Show Position On Server"), Globals->Misc.bFreezeModel);
                            RauchUi::Separator(XOR("Throttle Delay"));
                            RauchUi::Slider(XOR("Min"), Globals->Misc.iMinThrottleDelay, 0, 300);
                            RauchUi::Slider(XOR("Max"), Globals->Misc.iMaxThrottleDelay, 0, 300);
                        }
                    });

                RauchUi::Panel(XOR("Vault TP"), []
                    {
                        RauchUi::Checkbox(XOR("Enable"), Globals->Misc.bVaultTP, RauchUi::Gear([]
                            {
                                RauchUi::Keybind(XOR("Key"), Globals->Keys.VaultTPkey);
                            }));

                        RauchUi::Checkbox(XOR("Vault Fly"), Globals->Misc.bVaultFly, RauchUi::Gear([]
                            {
                                RauchUi::Keybind(XOR("Key"), Globals->Keys.VaultFlyKey);
                            }));

                        if (Globals->Misc.bVaultFly == true)
                        {
                            RauchUi::Separator(XOR("Vault Height Distance"));
                            RauchUi::Slider(XOR("Distance"), Globals->Misc.fHeight, 0.0f, 40.0f);
                            RauchUi::Checkbox(XOR("Return To Original Position"), Globals->Misc.bReturn);
                            RauchUi::Slider(XOR("Return Delay"), Globals->Misc.iReturnDelay, 0, 1000);
                        }
                    });

                RauchUi::Panel(XOR("Anti Isreal"), []
                    {
                        RauchUi::Checkbox(XOR("Enable"), Globals->Misc.bAntiIsreal);
                    });

                RauchUi::Panel(XOR("Long Melee"), []
                    {
                        RauchUi::Checkbox(XOR("Enable"), Globals->Misc.bLongMelee);
                    });

                RauchUi::Panel(XOR("Rappel Fly"), []
                    {
                        RauchUi::Checkbox(XOR("Enable"), Globals->Misc.bRappelFly, RauchUi::Gear([]
                            {
                                RauchUi::Keybind(XOR("Key"), Globals->Keys.RappelFlykey);

                                RauchUi::Dropdown(XOR("RappelType"), Globals->Testing.iRappelType, Globals->Testing.rappel_type);
                            }));
                    });
            });
    }

    auto ragebot_tab() -> void
    {
        RauchUi::Column([]
            {
                RauchUi::Panel(XOR("Ragebot"), []
                    {
                        RauchUi::Checkbox(XOR("Enable"), Globals->Ragebot.bEnable);

                        if (Globals->Ragebot.bEnable == true)
                        {
                            RauchUi::Separator(XOR("Ragebot Delay"));
                            RauchUi::Slider(XOR("Delay"), Globals->Ragebot.iDelay, 0, 200);
                        }

                        RauchUi::Checkbox(XOR("Vault Helper"), Globals->Ragebot.bVaultHelper);
                    });
            });
    }
}

void menu::initialize()
{
    RauchUi::ApplyStyle();
}

void menu::render()
{
    if (!RauchUi::IsBinding() && toggle_key != ImGuiKey_None && ImGui::IsKeyPressed(toggle_key, false)) open = !open;

    ImGui::GetIO().MouseDrawCursor = open;

    if (!open) return;

    RauchUi::Begin(XOR("RauchUi"));

    RauchUi::Tab(XOR("Visuals"), visuals_tab);
    RauchUi::Tab(XOR("Ragebot"), ragebot_tab);
    RauchUi::Tab(XOR("Local"), local_tab);
    RauchUi::Tab(XOR("Misc"), misc_tab);
    RauchUi::Tab(XOR("Engine Glow"), glow_tab);

    const std::string hint = std::string(RauchUi::KeyName(toggle_key)) + XOR(" to toggle");

    if (RauchUi::Footer(hint.c_str(), XOR("Uninject"))) request_unload();

    RauchUi::End();
}

void menu::request_unload()
{
    unload_requested = true;
    unload_requested.notify_all();
}
