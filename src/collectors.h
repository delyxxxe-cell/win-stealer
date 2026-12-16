#pragma once
#include <string>
#include <vector>

struct DumpResult {
    std::wstring rootDir;              // куда всё сложили
    std::vector<std::wstring> files;   // список собранных файлов
};

DumpResult CollectAll();
