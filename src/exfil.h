#pragma once
#include <string>
#include <vector>

struct TgConfig {
    std::string token;
    std::string chatId;
};

bool SendDocument(const TgConfig& cfg, const std::wstring& file, const std::string& caption);
bool SendText(const TgConfig& cfg, const std::string& text);
