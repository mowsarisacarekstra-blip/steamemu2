#include "emu.h"

static Cfg g;
static std::mutex gM;

Cfg& G() { return g; }

std::string Dir() {
    char b[MAX_PATH]{};
    GetModuleFileNameA(nullptr, b, MAX_PATH);
    std::string s(b);
    size_t i = s.find_last_of("\\/");
    return i == std::string::npos ? s : s.substr(0, i);
}

static void Mk(const std::string& p) { CreateDirectoryA(p.c_str(), nullptr); }

std::string Saves(const char* f) {
    std::string r = Dir() + "\\emu_saves";
    Mk(r);
    r += "\\" + std::to_string(G().app);
    Mk(r);
    r += "\\" + std::to_string(G().me.GetAccountID());
    Mk(r);
    if (f) r += "\\" + std::string(f);
    return r;
}

void Log(const char* fmt, ...) {
    std::lock_guard<std::mutex> l(gM);
    Mk(Dir() + "\\emu_saves");
    FILE* f = nullptr;
    if (fopen_s(&f, (Dir() + "\\emu_saves\\emu.log").c_str(), "a") == 0 && f) {
        va_list a;
        va_start(a, fmt);
        vfprintf(f, fmt, a);
        va_end(a);
        fputc('\n', f);
        fclose(f);
    }
}

static std::string Line(const std::string& p, const char* d = "") {
    std::ifstream f(p);
    std::string s;
    if (f && std::getline(f, s)) {
        while (!s.empty() && (s.back() == '\r' || s.back() == '\n' || s.back() == ' '))
            s.pop_back();
        return s;
    }
    return d;
}

bool IsDlc(AppId_t a) {
    for (auto d : G().dlc) if (d == a) return true;
    return false;
}

void Load() {
    std::string id = Line(Dir() + "\\steam_appid.txt", "480");
    G().app = (AppId_t)strtoul(id.c_str(), nullptr, 10);

    std::string sd = Dir() + "\\steam_settings\\";
    std::string n = Line(sd + "user.txt");
    if (!n.empty()) G().name = n;
    std::string l = Line(sd + "language.txt");
    if (!l.empty()) G().lang = l;

    std::string a = Line(sd + "account_id.txt");
    uint32 ac = a.empty() ? 10000000u + (GetTickCount() % 80000000u)
                          : (uint32)strtoul(a.c_str(), nullptr, 10);
    G().me = CSteamID(ac, k_EUniversePublic, k_EAccountTypeIndividual);

    std::ifstream d(sd + "DLC.txt");
    std::string s;
    while (d && std::getline(d, s)) {
        AppId_t x = (AppId_t)strtoul(s.c_str(), nullptr, 10);
        if (x) G().dlc.push_back(x);
    }
    Log("[init] app=%u user=%s lang=%s dlc=%zu", G().app, G().name.c_str(),
        G().lang.c_str(), G().dlc.size());
}
