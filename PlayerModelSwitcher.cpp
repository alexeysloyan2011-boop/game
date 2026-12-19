// PlayerModelSwitcher.cpp
// ScriptHookRDR SDK (PC) - uses the main.h / natives.h supplied in sdk.zip.
//
// Keys:
//   0 (top row) or NumPad 0 -> gan_cattlerustlers_h_01
//   9 (top row) or NumPad 9 -> restore the player actor enum captured at startup
//
// IMPORTANT:
// SWITCH_PLAYER_TO_ENUM is called exactly as declared in this SDK.
// This SDK does not expose a documented "keep John's animation set" option.
// Since gan_cattlerustlers_h_01 is an NPC, the NPC's own animation/movement
// set may be used after switching. This source does NOT promise John's
// animations will remain unchanged.

#include <Windows.h>
#include "main.h"
#include "natives.h"

namespace
{
    constexpr const char* kNpcModelName = "gan_cattlerustlers_h_01";

    constexpr int kPlayerIndex = 0;
    constexpr DWORD kLoopDelayMs = 10;
    constexpr DWORD kModelLoadTimeoutMs = 15000;
    constexpr DWORD kModelPollDelayMs = 50;
    constexpr DWORD kActionCooldownMs = 500;

    int  g_originalPlayerEnum = -1;
    int  g_npcEnum = -1;
    bool g_originalEnumCaptured = false;
    bool g_isNpcModelActive = false;

    bool WasPressedThisFrame(int vk, bool& wasDown)
    {
        const bool isDown = (GetAsyncKeyState(vk) & 0x8000) != 0;
        const bool justPressed = isDown && !wasDown;
        wasDown = isDown;
        return justPressed;
    }

    bool IsPlayerActorReady()
    {
        const Actor player = PLAYER::GET_PLAYER_ACTOR(kPlayerIndex);
        return player != 0 && ENTITY::IS_ACTOR_VALID(player);
    }

    bool CaptureOriginalPlayerEnum()
    {
        if (g_originalEnumCaptured)
            return true;

        if (!IsPlayerActorReady())
            return false;

        const Actor player = PLAYER::GET_PLAYER_ACTOR(kPlayerIndex);
        const int actorEnum = ACTOR::GET_ACTOR_ENUM(player);

        if (actorEnum < 0)
            return false;

        g_originalPlayerEnum = actorEnum;
        g_originalEnumCaptured = true;
        return true;
    }

    bool RequestAndWaitForActor(int actorEnum)
    {
        if (actorEnum < 0)
            return false;

        STREAM::STREAMING_REQUEST_ACTOR(actorEnum, TRUE, TRUE);

        DWORD waited = 0;
        while (waited < kModelLoadTimeoutMs)
        {
            if (STREAM::STREAMING_IS_ACTOR_LOADED(actorEnum, 0))
                return true;

            WAIT(kModelPollDelayMs);
            waited += kModelPollDelayMs;
        }

        return STREAM::STREAMING_IS_ACTOR_LOADED(actorEnum, 0) != FALSE;
    }

    void SwitchToNpc()
    {
        if (g_isNpcModelActive)
            return;

        if (!CaptureOriginalPlayerEnum())
            return;

        if (g_npcEnum < 0)
            g_npcEnum = ACTOR::GET_ACTOR_ENUM_FROM_STRING(kNpcModelName);

        if (g_npcEnum < 0)
            return;

        if (!RequestAndWaitForActor(g_npcEnum))
            return;

        // Native signature in this SDK:
        // ACTOR::SWITCH_PLAYER_TO_ENUM(Actor actor, float value)
        ACTOR::SWITCH_PLAYER_TO_ENUM(static_cast<Actor>(g_npcEnum), 0.0f);
        WAIT(100);

        g_isNpcModelActive = true;
    }

    void RestoreOriginalPlayer()
    {
        if (!g_originalEnumCaptured || !g_isNpcModelActive)
            return;

        if (!RequestAndWaitForActor(g_originalPlayerEnum))
            return;

        ACTOR::SWITCH_PLAYER_TO_ENUM(
            static_cast<Actor>(g_originalPlayerEnum), 0.0f);
        WAIT(100);

        g_isNpcModelActive = false;
    }

    void scriptMain()
    {
        bool topZeroWasDown = false;
        bool padZeroWasDown = false;
        bool topNineWasDown = false;
        bool padNineWasDown = false;
        DWORD lastActionTick = 0;

        // Wait until the player actor exists, then remember the actual
        // starting actor enum rather than guessing John's model name.
        while (!CaptureOriginalPlayerEnum())
            WAIT(250);

        while (true)
        {
            const bool zeroPressed =
                WasPressedThisFrame('0', topZeroWasDown) ||
                WasPressedThisFrame(VK_NUMPAD0, padZeroWasDown);

            const bool ninePressed =
                WasPressedThisFrame('9', topNineWasDown) ||
                WasPressedThisFrame(VK_NUMPAD9, padNineWasDown);

            const DWORD now = GetTickCount();

            if ((zeroPressed || ninePressed) &&
                (now - lastActionTick) >= kActionCooldownMs)
            {
                lastActionTick = now;

                if (zeroPressed)
                    SwitchToNpc();
                else if (ninePressed)
                    RestoreOriginalPlayer();
            }

            WAIT(kLoopDelayMs);
        }
    }
}

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID)
{
    if (reason == DLL_PROCESS_ATTACH)
    {
        DisableThreadLibraryCalls(module);
        scriptRegister(module, scriptMain);
    }
    else if (reason == DLL_PROCESS_DETACH)
    {
        scriptUnregister(module);
    }

    return TRUE;
}
