#include "zip.h"
#include "../third_party/miniz.h"
#include <windows.h>
#include <filesystem>
#include <fstream>

namespace fs = std::filesystem;

bool ZipDirectory(const std::wstring& dir, const std::wstring& outZip) {
    mz_zip_archive zip;
    memset(&zip, 0, sizeof(zip));
    if (!mz_zip_writer_init_file(&zip, WideToUtf8(outZip).c_str(), 0))
        return false;

    std::error_code ec;
    for (auto& e : fs::recursive_directory_iterator(dir, ec)) {
        if (ec || !e.is_regular_file()) continue;
        auto rel = fs::relative(e.path(), dir).string();
        auto fname = WideToUtf8(e.path().wstring());
        if (!mz_zip_writer_add_file(&zip, rel.c_str(), fname.c_str(), nullptr, 0, MZ_DEFAULT_COMPRESSION)) {
            mz_zip_writer_end(&zip);
            return false;
        }
    }
    mz_zip_writer_finalize_archive(&zip);
    mz_zip_writer_end(&zip);
    return true;
}
