#include "executable.h"

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <bcrypt.h>

#include <array>
#include <fstream>

namespace sparking {
namespace {
constexpr std::uintmax_t executable_size = 150258760;
constexpr std::array<unsigned char, 32> executable_sha256{
    0x5a, 0x4e, 0x46, 0x81, 0x83, 0xd6, 0x20, 0xee,
    0x7f, 0x05, 0x13, 0x73, 0x82, 0x0c, 0x7f, 0x9b,
    0x7f, 0xff, 0xaa, 0xde, 0x3f, 0x23, 0xd7, 0x76,
    0x2f, 0x3d, 0xc0, 0xcd, 0x3f, 0x88, 0x68, 0x8f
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
