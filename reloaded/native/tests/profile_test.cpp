#include "profile.h"

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

#include <iostream>

int wmain(int argc, wchar_t** argv)
{
    if (argc != 2 || !sparking::supported_executable(argv[1])) {
        std::cerr << "The shipping executable failed the startup size or digest check.\n";
        return 1;
    }

    // Use the same relative addresses as the loaded game, without executing game code.
    const auto file = CreateFileW(argv[1], GENERIC_READ, FILE_SHARE_READ, nullptr,
                                  OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        std::cerr << "Cannot open the shipping executable.\n";
        return 1;
    }
    const auto mapping = CreateFileMappingW(file, nullptr, PAGE_READONLY | SEC_IMAGE_NO_EXECUTE, 0, 0, nullptr);
    CloseHandle(file);
    const auto view = mapping ? MapViewOfFile(mapping, FILE_MAP_READ, 0, 0, 0) : nullptr;
    if (mapping) CloseHandle(mapping);
    if (!view) {
        std::cerr << "Cannot map the shipping executable as a read-only image.\n";
        return 1;
    }

    const auto base = reinterpret_cast<sparking::Address>(view);
    const auto bound = sparking::bound_image(base);
    const auto api = sparking::engine_api(base);
    UnmapViewOfFile(view);
    if (!bound) std::cerr << "Required engine signatures or image size differ.\n";
    if (!api.character_record) std::cerr << "Fighter record lookup signature differs.\n";
    if (!api.text_key) std::cerr << "Dialogue text key signature differs.\n";
    if (!api.voice_component) std::cerr << "Voice component signature differs.\n";
    return bound && api.character_record && api.text_key && api.voice_component ? 0 : 1;
}
