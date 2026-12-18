#include <fstream>
#include <iostream>
#include <Common.h>

int main(int argc, char** argv)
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

    return 0;
}