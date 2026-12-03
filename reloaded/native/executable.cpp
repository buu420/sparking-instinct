#include "executable.h"

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <bcrypt.h>

#include <array>
#include <fstream>

namespace sparking {
namespace {
constexpr std::uintmax_t executable_size = 150252104;
constexpr std::array<unsigned char, 32> executable_sha256{
    0xae, 0x93, 0x5d, 0x29, 0xe3, 0x4e, 0xb1, 0x24,
    0xf8, 0xdb, 0x64, 0xe6, 0xab, 0x63, 0x73, 0xb5,
    0x93, 0x12, 0xce, 0x59, 0x32, 0xe2, 0xe8, 0xea,
    0xec, 0x61, 0x3d, 0xc8, 0xcd, 0xc7, 0xc2, 0x4c
};
}

bool supported_executable(const std::filesystem::path& executable)
{
    std::error_code error;
    if (_wcsicmp(executable.filename().c_str(), L"SparkingZERO-Win64-Shipping.exe") != 0 ||
        std::filesystem::file_size(executable, error) != executable_size || error) return false;
    std::ifstream file(executable, std::ios::binary);
    if (!file) return false;

    BCRYPT_ALG_HANDLE algorithm{};
    if (BCryptOpenAlgorithmProvider(&algorithm, BCRYPT_SHA256_ALGORITHM, nullptr, 0) < 0)
        return false;
    BCRYPT_HASH_HANDLE hash{};
    bool success = BCryptCreateHash(algorithm, &hash, nullptr, 0, nullptr, 0, 0) >= 0;
    std::array<unsigned char, 32> actual{};
    if (success) {
        std::array<unsigned char, 64 * 1024> bytes{};
        while (file && success) {
            file.read(reinterpret_cast<char*>(bytes.data()), bytes.size());
            if (const auto count = file.gcount(); count > 0)
                success = BCryptHashData(hash, bytes.data(), static_cast<ULONG>(count), 0) >= 0;
        }
        success = success && file.eof() && !file.bad() &&
            BCryptFinishHash(hash, actual.data(), static_cast<ULONG>(actual.size()), 0) >= 0;
        BCryptDestroyHash(hash);
    }
    BCryptCloseAlgorithmProvider(algorithm, 0);
    return success && actual == executable_sha256;
}
}
