
#include "Common.h"
#include <hwinfo/hwinfo.h>
#include <monocypher-ed25519.h>
#include <nlohmann/json.hpp>

constexpr char hexmap[] = {'0', '1', '2', '3', '4', '5', '6', '7',
                           '8', '9', 'a', 'b', 'c', 'd', 'e', 'f'};



std::string bytes_to_hex(std::span<const uint8_t> bytes)
{
    std::string s(bytes.size() * 2, ' ');
    for (int i = 0; i < bytes.size(); ++i) 
    {
    s[2 * i]     = hexmap[(bytes[i] & 0xF0) >> 4];
    s[2 * i + 1] = hexmap[bytes[i] & 0x0F];
    }
    return s;
}

std::vector<uint8_t> HexStringToBytes(std::string_view hex)
{
    if ( hex.size() % 2 != 0 )
        return {};

    std::vector<uint8_t> bytes;
    for ( size_t i = 0; i < hex.size(); i += 2 )
    {
        int value = 0;
        std::from_chars_result result = std::from_chars(hex.data() + i, hex.data() + i + 2, value, 16);
        if ( result.ec != std::errc{} )
            return {};

        bytes.push_back(value);
    }

    return bytes;
}

std::string SignString(
    std::string_view salt,
    std::string_view public_key,
    std::string_view version
)
{
    std::string sign_string;
    sign_string += salt;
    sign_string += public_key;
    sign_string += version;
    return sign_string;
}



bool VerifyServer(
    std::string_view json, 
    std::span<const std::string> public_keys,
    std::span<const std::string> versions
)
{
    nlohmann::json data = nlohmann::json::parse(json);

    std::string signature = data["signature"];

    nlohmann::json content = data["content"];
    std::string salt = content["salt"];
    std::string public_key = content["public_key"];
    std::string version = content["version"];


    if ( std::find(public_keys.begin(), public_keys.end(), public_key) == public_keys.end() )
        return false;

    if ( std::find(versions.begin(), versions.end(), version) == versions.end() )
        return false;

    std::string sign_string = SignString(salt, public_key, version);

    const std::vector<uint8_t> public_key_bytes = HexStringToBytes(public_key);
    if ( public_key_bytes.size() != sizeof(HardwareKey::public_key) )
        return false;

    const std::vector<uint8_t> signature_bytes = HexStringToBytes(signature);
    if ( signature_bytes.size() != SIGNATURE_SIZE )
        return false;

    const int error = crypto_ed25519_check(
        signature_bytes.data(), 
        public_key_bytes.data(), 
        (const uint8_t*)sign_string.data(), sign_string.size()
    );
    return error == 0;
}

