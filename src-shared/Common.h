#pragma once
#include <cstdint>
#include <string>
#include <string_view>
#include <span>
#include <vector>

struct HardwareKey
{
    uint8_t secret_key[64];
    uint8_t public_key[32];
};


bool VerifyServer(
    std::string_view json, 
    std::span<const std::string> public_keys,
    std::span<const std::string> versions
);

bool VerifyClient(const char* address, const char* version);

std::string GenerateKey();

// private
std::string bytes_to_hex(std::span<const uint8_t> bytes);
std::vector<uint8_t> HexStringToBytes(std::string_view hex);
std::string SignString(
    std::string_view salt,
    std::string_view public_key,
    std::string_view version
);

static constexpr size_t SIGNATURE_SIZE = 64;