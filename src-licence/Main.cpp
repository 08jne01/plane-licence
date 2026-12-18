#include <cstdio>
#include <cstdlib>
#include <Common.h>

void PrintError(int error)
{
    char buffer[256];
    errno_t str_error = strerror_s(buffer, sizeof(buffer), error);

    if ( str_error == 0 )
    {
        printf("ERROR: %s\n", buffer);
    }
    else
    {
        printf("ERROR: %d\n", error);
    }
}

int main(int argc, char** argv)
{
    FILE* file = nullptr;
    errno_t error = fopen_s(&file, "key.txt", "w+");
    if ( error == 0 )
    {
        std::string key = GenerateKey();
        size_t n_objects = fwrite(key.data(), key.size(), 1, file);
    }
    else
    {
        PrintError(error);
    }

    error = fclose(file);
    if ( error != 0 )
    {
        PrintError(error);
    }

    return 0;
}