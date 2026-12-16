#pragma once
#include <windows.h>
#include <string>
#include <vector>
#include <shlobj.h>

std::wstring GetUserProfile();
std::wstring GetAppData(bool local);
std::wstring GetTempPathW_();
std::vector<std::wstring> ListDirs(const std::wstring& path);
bool IsDebuggerPresent_();
void SleepObf();
std::string WideToUtf8(const std::wstring& w);
std::wstring Utf8ToWide(const std::string& s);
