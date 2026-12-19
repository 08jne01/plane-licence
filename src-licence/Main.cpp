#include <fstream>
#include <iostream>
#include <licence/Licence.h>
#include <licence/Common.h>
#include <obfusheader.h>

static void WriteKey();
static void Test(const char* version);

int main(int argc, char** argv)
{
    Test("v0.50.0");
    if ( argc >= 2 )
    {
        CALL(&Test, argv[1]);
        return 0;
    }

    WriteKey();
    return 0;
}

static void Test(const char* version)
{
    std::println(std::cout, "{}", CALL(&GenerateKey));
    const bool verified = CALL(&VerifyClient, version);
    if ( verified )
        std::println(std::cout, "{}", OBF("VERIFIED"));
    else
        std::println(std::cout, "{}", OBF("REJECTED"));
}

static void WriteKey()
{
    const char* key_path = "key.txt";
    std::ofstream file(key_path);

    if ( file.is_open() )
    {
        std::string key = GenerateKey();
        file.write(key.data(), std::streamsize(key.size()));
    }
    else
    {
        std::println(std::cout, "ERROR: failed to open {}", key_path);
    }
}