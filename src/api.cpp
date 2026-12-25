#include "emu.h"

static bool gInit = false;
static std::vector<CCallbackBase*> gCb;
static char gBuf[4096];

extern "C" {

S_API bool SteamAPI_Init() {
    if (gInit) return true;
    Load();
    if (!G().app) { Log("[init] appid yok"); return false; }
    gInit = true;
    Log("[init] TAMAM %u", G().app);
    return true;
}

S_API int SteamAPI_InitFlat(SteamErrMsg* m) {
    if (!SteamAPI_Init()) {
        if (m) strncpy_s(*m, "appid yok", sizeof(*m));
        return 1;
    }
    return 0;
}

S_API void SteamAPI_Shutdown() { gInit = false; }
S_API bool SteamAPI_IsSteamRunning() { return true; }
S_API bool SteamAPI_RestartAppIfNecessary(uint32) { return false; }
S_API void* SteamInternal_CreateInterface(const char* v) { return Iface(v); }
S_API void* SteamInternal_FindOrCreateUserInterface(HSteamUser, const char* v) { return Iface(v); }
S_API void* SteamInternal_FindOrCreateGameServerInterface(HSteamUser, const char* v) { return Iface(v); }
S_API void* SteamInternal_ContextInit(void* p) { return p; }
S_API HSteamPipe SteamAPI_GetHSteamPipe() { return P; }
S_API HSteamUser SteamAPI_GetHSteamUser() { return U; }

S_API void SteamAPI_RegisterCallback(CCallbackBase* c, int) {
    if (c) gCb.push_back(c);
}

S_API void SteamAPI_UnregisterCallback(CCallbackBase* c) {
    gCb.erase(std::remove(gCb.begin(), gCb.end(), c), gCb.end());
}

S_API void SteamAPI_RegisterCallResult(CCallResultBase*, SteamAPICall_t) {}
S_API void SteamAPI_UnregisterCallResult(CCallResultBase*, SteamAPICall_t) {}

S_API void SteamAPI_RunCallbacks() {
    memset(gBuf, 0, sizeof(gBuf));
    for (auto* c : gCb) {
        using Fn = void(__thiscall*)(void*, void*);
        ((Fn)((*(void***)c)[0]))(c, gBuf);
    }
}

S_API void SteamAPI_ManualDispatch_Init() {}
S_API void SteamAPI_ManualDispatch_RunFrame(HSteamPipe) {}
S_API bool SteamAPI_ManualDispatch_GetNextCallback(HSteamPipe, CallbackMsg_t*) { return false; }
S_API void SteamAPI_ManualDispatch_FreeLastCallback(HSteamPipe) {}
S_API bool SteamAPI_ManualDispatch_GetAPICallResult(HSteamPipe, SteamAPICall_t, void*, int, int, bool*) { return false; }

S_API HSteamPipe SteamAPI_ISteamClient_CreateSteamPipe(ISteamClient*) { return P; }
S_API bool SteamAPI_ISteamClient_BReleaseSteamPipe(ISteamClient*, HSteamPipe) { return true; }
S_API HSteamUser SteamAPI_ISteamClient_ConnectToGlobalUser(ISteamClient*, HSteamPipe) { return U; }
S_API void SteamAPI_ISteamClient_ReleaseUser(ISteamClient*, HSteamPipe, HSteamUser) {}
S_API void SteamAPI_ISteamClient_RunFrame(ISteamClient*) {}

#define CG(fn, ifc, T) S_API T* SteamAPI_ISteamClient_##fn(ISteamClient*, HSteamUser, HSteamPipe, const char* v) { (void)v; return (T*)Iface(ifc); }
CG(GetISteamUser, STEAMUSER_INTERFACE_VERSION, ISteamUser)
CG(GetISteamApps, STEAMAPPS_INTERFACE_VERSION, ISteamApps)
CG(GetISteamUtils, STEAMUTILS_INTERFACE_VERSION, ISteamUtils)
CG(GetISteamFriends, STEAMFRIENDS_INTERFACE_VERSION, ISteamFriends)
CG(GetISteamUserStats, STEAMUSERSTATS_INTERFACE_VERSION, ISteamUserStats)
CG(GetISteamRemoteStorage, STEAMREMOTESTORAGE_INTERFACE_VERSION, ISteamRemoteStorage)

S_API CSteamID SteamAPI_ISteamUser_GetSteamID(ISteamUser*) { return G().me; }
S_API bool SteamAPI_ISteamUser_BLoggedOn(ISteamUser*) { return true; }
S_API uint32 SteamAPI_ISteamUtils_GetAppID(ISteamUtils*) { return G().app; }
S_API bool SteamAPI_ISteamUtils_IsOverlayEnabled(ISteamUtils*) { return false; }
S_API const char* SteamAPI_ISteamApps_GetCurrentGameLanguage(ISteamApps*) { return G().lang.c_str(); }
S_API bool SteamAPI_ISteamApps_BIsSubscribed(ISteamApps*) { return true; }
S_API bool SteamAPI_ISteamApps_BIsDlcInstalled(ISteamApps*, AppId_t a) { return IsDlc(a); }
S_API const char* SteamAPI_ISteamFriends_GetPersonaName(ISteamFriends*) { return G().name.c_str(); }

}
