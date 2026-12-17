#pragma once
#include <cstdint>
#include <string>
#include <string_view>
#include <span>

struct HardwareKey
{
    uint8_t secret_key[64];
    uint8_t public_key[32];
};

bool Verify(
    std::string_view json, 
    std::span<const std::string> public_keys,
    std::span<const std::string> versions
);

bool Verify(std::string_view address);

std::string GenerateKey();