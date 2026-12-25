#pragma once
#define WIN32_LEAN_AND_MEAN
#define STEAM_API_EXPORTS
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstdarg>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <string>
#include <vector>
#include <fstream>
#include <algorithm>
#include <utility>
#include "steam/steam_api.h"

constexpr HSteamUser U = 1;
constexpr HSteamPipe P = 1;

struct Cfg {
    AppId_t app = 0;
    CSteamID me;
    std::string name = "Player";
    std::string lang = "turkish";
    std::vector<AppId_t> dlc;
};

Cfg& G();
std::string Dir();
std::string Saves(const char* f = nullptr);
void Log(const char* fmt, ...);
void Load();
bool IsDlc(AppId_t a);
void* Iface(const char* v);

template<class T> struct Z { static T g() { return T{}; } };
template<> struct Z<const char*> { static const char* g() { return ""; } };
template<> struct Z<CSteamID> { static CSteamID g() { return CSteamID(); } };
#define S0(r, s) r s override { return Z<r>::g(); }
#define SV(s) void s override {}
