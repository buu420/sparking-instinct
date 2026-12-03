#pragma once

#include "executable.h"
#include "unreal.h"

namespace sparking {
constexpr Address tick_rva = 0x4aad7e0;
constexpr Address load_map_rva = 0x5064a00;

bool bound_image(Address base);
EngineApi engine_api(Address base);
}

