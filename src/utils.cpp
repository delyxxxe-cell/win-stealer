#include "utils.h"
#include <filesystem>
#include <chrono>
#include <random>
#include <sstream>
#include <iomanip>

namespace fs = std::filesystem;

std::wstring GetUserProfile() {
    wchar_t buf[MAX_PATH];
    SHGetFolderPathW(nullptr, CSIDL_PROFILE, nullptr, 0, buf);
    return buf;
}

std::wstring GetAppData(bool local) {
    wchar_t buf[MAX_PATH];
    SHGetFolderPathW(nullptr, local ? CSIDL_LOCAL_APPDATA : CSIDL_APPDATA, nullptr, 0, buf);
    return buf;
}

std::wstring GetTempPathW_() {
    wchar_t buf[MAX_PATH];
    GetTempPathW(MAX_PATH, buf);
    return buf;
}

std::vector<std::wstring> ListDirs(const std::wstring& path) {
    std::vector<std::wstring> out;
    std::error_code ec;
    for (auto& e : fs::directory_iterator(path, ec))
        if (e.is_directory()) out.push_back(e.path().wstring());
    return out;
}

bool IsDebuggerPresent_() {
    return ::IsDebuggerPresent() != FALSE;
}

void SleepObf() {
    // Песочница: Sleep должен реально спать
    auto t1 = std::chrono::steady_clock::now();
    ::Sleep(5000);
    auto t2 = std::chrono::steady_clock::now();
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(t2 - t1).count();
    if (ms < 1000) {
        // Песочница — выходим
        ExitProcess(0);
    }
    // рандомная добавка
    std::mt19937 rng((unsigned)std::chrono::system_clock::now().time_since_epoch().count());
    ::Sleep(500 + (rng() % 1500));
}

std::string WideToUtf8(const std::wstring& w) {
    int len = WideCharToMultiByte(CP_UTF8, 0, w.c_str(), (int)w.size(), nullptr, 0, nullptr, nullptr);
    std::string s(len, 0);
    WideCharToMultiByte(CP_UTF8, 0, w.c_str(), (int)w.size(), &s[0], len, nullptr, nullptr);
    return s;
}

std::wstring Utf8ToWide(const std::string& s) {
    int len = MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), nullptr, 0);
    std::wstring w(len, 0);
    MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), &w[0], len);
    return w;
}
