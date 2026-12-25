#include "emu.h"

class CUser final : public ISteamUser {
public:
    HSteamUser GetHSteamUser() override { return U; }
    bool BLoggedOn() override { return true; }
    CSteamID GetSteamID() override { return G().me; }
    bool BIsBehindNAT() override { return false; }
    bool BIsPhoneIdentifying() override { return false; }
    bool BIsPhoneRequiringVerification() override { return false; }
    bool BIsPhoneVerified() override { return true; }
    bool BIsTwoFactorEnabled() override { return false; }
    S0(int, GetPlayerSteamLevel())
    bool BUserHasLicenseForApp(CSteamID, AppId_t) override { return true; }
    SteamAPICall_t RequestStoreAuthURL(const char*) override { return 0; }
    const char* GetGameBadgeLevel(int, bool) override { return "0"; }
    HAuthTicket GetAuthSessionTicket(void* p, int cb, uint32* pcb,
                                     const SteamNetworkingIdentity*) override {
        int n = cb < 64 ? cb : 64;
        for (int i = 0; i < n; ++i) ((uint8*)p)[i] = (uint8)(0x41 + i);
        if (pcb) *pcb = (uint32)n;
        return ++m_t;
    }
    HAuthTicket GetAuthTicketForWebApi(const char*) override { return ++m_t; }
    EBeginAuthSessionResult BeginAuthSession(const void*, int, CSteamID) override {
        return k_EBeginAuthSessionResultOK;
    }
    void CancelAuthTicket(HAuthTicket) override {}
    void EndAuthSession(CSteamID) override {}
    SV(TrackAppUsageEvent(CGameID, int, const char*))
private:
    HAuthTicket m_t = 0;
};

class CApps final : public ISteamApps {
public:
    bool BIsSubscribed() override { return true; }
    bool BIsLowViolence() override { return false; }
    bool BIsCybercafe() override { return false; }
    bool BIsVACBanned() override { return false; }
    const char* GetCurrentGameLanguage() override { return G().lang.c_str(); }
    const char* GetAvailableGameLanguages() override { return G().lang.c_str(); }
    bool BIsSubscribedApp(AppId_t a) override { return a == G().app || IsDlc(a); }
    bool BIsDlcInstalled(AppId_t a) override { return IsDlc(a); }
    bool BIsAppInstalled(AppId_t a) override { return a == G().app || IsDlc(a); }
    CSteamID GetAppOwner() override { return G().me; }
    int GetAppBuildId() override { return 1; }
    uint32 GetEarliestPurchaseUnixTime(AppId_t) override { return 1600000000; }
    bool GetAppInstallDir(AppId_t, char* p, uint32 cb) override {
        if (cb) strncpy_s(p, cb, Dir().c_str(), cb - 1);
        return true;
    }
    uint32 GetInstalledDepots(AppId_t, DepotId_t* p, uint32 max) override {
        if (max) { p[0] = G().app; return 1; }
        return 0;
    }
    SteamAPICall_t GetFileDetails(const char*) override { return 0; }
    int GetDLCCount() override { return (int)G().dlc.size(); }
    bool BGetDLCDataByIndex(int i, AppId_t* id, bool* av, char* name, int cb) override {
        if (i < 0 || i >= (int)G().dlc.size()) return false;
        *id = G().dlc[i];
        *av = true;
        strncpy_s(name, cb, ("DLC " + std::to_string(G().dlc[i])).c_str(), cb - 1);
        return true;
    }
    const char* GetLaunchQueryParam(const char*) override { return ""; }
    void GetLaunchCommandLine(char* p, int cb) override { if (cb) p[0] = 0; }
    SV(MarkContentCorrupt(bool))
    bool GetDlcDownloadProgress(AppId_t, uint64*, uint64*) override { return false; }
    uint32 GetNumBetas(int*, int*) override { return 0; }
    S0(bool, GetBetaInfo(int, uint32*, int*, char*, int))
    SV(SetActiveBeta(const char*))
    S0(bool, BIsSubscribedFromFamilyShare())
    S0(bool, BIsSubscribedFromFreeWeekend())
    bool BGameIDIsCurrentApp(CGameID) override { return true; }
    uint32 GetAppIDFromGameID(CGameID) override { return G().app; }
};

class CUtils final : public ISteamUtils {
public:
    uint32 GetSecondsSinceAppActive() override { return 0; }
    uint32 GetSecondsSinceComputerActive() override { return 1; }
    EUniverse GetConnectedUniverse() override { return k_EUniversePublic; }
    uint32 GetServerRealTime() override { return (uint32)time(nullptr); }
    const char* GetIPCountry() override { return "TR"; }
    bool GetImageSize(int, uint32*, uint32*) override { return false; }
    bool GetImageRGBA(int, uint8*, int) override { return false; }
    bool GetCSERIPPort(uint32*, uint16*) override { return false; }
    uint8 GetCurrentBatteryPower() override { return 255; }
    uint32 GetAppID() override { return G().app; }
    void SetOverlayNotificationPosition(ENotificationPosition) override {}
    bool IsAPICallCompleted(SteamAPICall_t, bool* f) override { if (f) *f = false; return false; }
    bool GetAPICallResult(SteamAPICall_t, void*, int, int, bool*) override { return false; }
    void SetWarningMessageHook(SteamAPIWarningMessageHook_t) override {}
    bool IsOverlayEnabled() override { return false; }
    bool BOverlayNeedsPresent() override { return false; }
    ECheckFileSignature CheckFileSignature(const char*) override {
        return k_ECheckFileSignatureValidSignature;
    }
    const char* GetSteamUILanguage() override { return G().lang.c_str(); }
    bool IsSteamRunningInVR() override { return false; }
    bool IsSteamInBigPictureMode() override { return false; }
    bool IsVROverlayShowing() override { return false; }
    bool IsSteamChinaLauncher() override { return false; }
    uint32 GetIPCCallCount() override { return 0; }
    bool IsRunningOnSteamDeck() override { return false; }
    int GetDpiScaleFactor() override { return 100; }
    SV(StartVRDashboard())
    SV(SetVRHeadsetStreamingEnabled(bool))
    S0(bool, IsVRHeadsetStreamingEnabled())
    SV(ShowFloatingGamepadTextInput(EFloatingGamepadTextInputMode, int, int, int, int))
    SV(SetGameLauncherMode(bool))
    SV(InitFilterText(uint32))
    S0(uint32, FilterText(uint32, uint32, const char*, char*, uint32))
};

class CFriends final : public ISteamFriends {
public:
    const char* GetPersonaName() override { return G().name.c_str(); }
    EPersonaState GetPersonaState() override { return k_EPersonaStateOnline; }
    int GetFriendCount(EFriendFlags) override { return 0; }
    CSteamID GetFriendByIndex(int, EFriendFlags) override { return CSteamID(); }
    const char* GetFriendPersonaName(CSteamID) override { return "Friend"; }
    EPersonaState GetFriendPersonaState(CSteamID) override { return k_EPersonaStateOffline; }
    bool GetFriendGamePlayed(CSteamID, FriendGameInfo_t*) override { return false; }
    int GetSmallFriendAvatar(CSteamID) override { return 0; }
    int GetMediumFriendAvatar(CSteamID) override { return 0; }
    int GetLargeFriendAvatar(CSteamID) override { return 0; }
    bool RequestUserInformation(CSteamID, bool) override { return false; }
    void ActivateGameOverlay(const char*) override {}
    SV(ActivateGameOverlayInviteDialog(CSteamID))
    SV(ActivateGameOverlayToStore(AppId_t, EOverlayToStoreFlag))
    SV(ActivateGameOverlayToUser(const char*, CSteamID))
    SV(ActivateGameOverlayToWebPage(const char*))
    SV(ActivateGameOverlayToWebPageMode(const char*, EActivateGameOverlayToWebPageMode))
    SV(SetInGameVoiceSpeaking(CSteamID, bool))
    S0(bool, SetRichPresence(const char*, const char*))
    S0(bool, ClearRichPresence())
    S0(const char*, GetFriendRichPresence(CSteamID, const char*))
    S0(bool, SetListenForFriendsMessages(bool))
    S0(bool, ReplyToFriendMessage(CSteamID, const char*))
    S0(bool, GetFriendMessage(CSteamID, int, void*, int, uint32*))
    S0(bool, GetFriendsGroupCount())
    S0(bool, GetFriendsGroupIDByIndex(int))
    S0(const char*, GetFriendsGroupName(short))
    S0(short, GetFriendsGroupMembersCount(short))
    S0(int, GetClanCount())
    S0(CSteamID, GetClanByIndex(int))
    S0(const char*, GetClanName(CSteamID))
    S0(int, GetFriendCountFromSource(CSteamID))
    S0(CSteamID, GetFriendFromSourceByIndex(CSteamID, int))
    S0(bool, IsUserInSource(CSteamID, CSteamID))
};

class CStats final : public ISteamUserStats {
public:
    bool RequestCurrentStats() override { return true; }
    bool GetStat(const char*, int32* p) override { *p = 0; return true; }
    bool GetStat(const char*, float* p) override { *p = 0.f; return true; }
    bool SetStat(const char*, int32) override { return true; }
    bool SetStat(const char*, float) override { return true; }
    bool UpdateAvgRateStat(const char*, float, double) override { return true; }
    bool GetAchievement(const char*, bool* p) override { *p = false; return true; }
    bool SetAchievement(const char* n) override { Log("[basarim] %s", n); return true; }
    bool ClearAchievement(const char*) override { return true; }
    bool GetAchievementAndUnlockTime(const char*, bool* p, uint32* t) override {
        *p = false;
        *t = (uint32)time(nullptr);
        return true;
    }
    bool StoreStats() override { return true; }
    int GetAchievementIcon(const char*) override { return 0; }
    const char* GetAchievementDisplayAttribute(const char*, const char*) override { return "0"; }
    bool IndicateAchievementProgress(const char*, uint32, uint32) override { return true; }
    uint32 GetNumAchievements() override { return 0; }
    const char* GetAchievementName(uint32) override { return ""; }
    SteamAPICall_t RequestUserStats(CSteamID) override { return 0; }
    bool GetUserStat(CSteamID, const char*, int32*) override { return true; }
    bool GetUserStat(CSteamID, const char*, float*) override { return true; }
    bool GetUserAchievement(CSteamID, const char*, bool*) override { return true; }
    bool GetUserAchievementAndUnlockTime(CSteamID, const char*, bool*, uint32*) override {
        return true;
    }
    bool ResetAllStats(bool) override { return true; }
    S0(bool, StoreUserStats(CSteamID))
};

class CStorage final : public ISteamRemoteStorage {
public:
    bool FileWrite(const char* f, const void* d, int32 n) override {
        std::ofstream o(Saves(f), std::ios::binary);
        o.write((const char*)d, n);
        return o.good();
    }
    int32 FileRead(const char* f, void* d, uint32 n) override {
        std::ifstream i(Saves(f), std::ios::binary);
        if (!i) return 0;
        i.read((char*)d, n);
        return (int32)i.gcount();
    }
    bool FileExists(const char* f) override { return GetFileSize(f) >= 0; }
    int32 GetFileSize(const char* f) override {
        std::ifstream i(Saves(f), std::ios::ate);
        return i ? (int32)i.tellg() : -1;
    }
    S0(bool, FileDelete(const char*))
    S0(bool, FileForget(const char*))
    S0(bool, FilePersisted(const char*))
    S0(int32, GetFileCount())
    S0(const char*, GetFileNameAndSize(int, int32*))
    S0(bool, GetQuota(uint64*, uint64*))
    S0(uint64, GetFileTimestamp(const char*))
    S0(bool, SetSyncPlatforms(const char*, ERemoteStoragePlatform))
    S0(ERemoteStoragePlatform, GetSyncPlatforms(const char*))
};

void* Iface(const char* v) {
    static CUser u;
    static CApps a;
    static CUtils t;
    static CFriends f;
    static CStats s;
    static CStorage st;
    if (!v) return nullptr;
    if (!strcmp(v, STEAMUSER_INTERFACE_VERSION)) return &u;
    if (!strcmp(v, STEAMAPPS_INTERFACE_VERSION)) return &a;
    if (!strcmp(v, STEAMUTILS_INTERFACE_VERSION)) return &t;
    if (!strcmp(v, STEAMFRIENDS_INTERFACE_VERSION)) return &f;
    if (!strcmp(v, STEAMUSERSTATS_INTERFACE_VERSION)) return &s;
    if (!strcmp(v, STEAMREMOTESTORAGE_INTERFACE_VERSION)) return &st;
    Log("[iface] EKSIK: %s", v);
    return nullptr;
}
