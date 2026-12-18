#include <httplib.h>
#include <iostream>

#define __STDC_WANT_LIB_EXT1__ 1
#include <stdio.h>

#include <Common.h>

std::vector<std::string> GetEntries(const char* file_path)
{
    FILE* file = nullptr;

    int result = fopen_s(&file, file_path, "r");

    if ( result != 0 )
    {
        const char* error = strerror(result);
        printf("ERROR: %s\n", error);
        return {};
    }

    char buffer[512];

    std::vector<std::string> entries;
    while ( fgets(buffer, sizeof(buffer), file) != nullptr )
    {
        const size_t newline_index = strcspn(buffer, "\r\n");
        buffer[newline_index] = '\0';
        entries.emplace_back(buffer);
    }

    int error = fclose(file);
    if ( error != 0 )
    {
        const char* error = strerror(result);
        printf("ERROR: %s\n", error);
    }

    return entries;
}

int main(int argc, char** argv)
{
    httplib::Server server;

    server.Get("/licence", [](const httplib::Request& request, httplib::Response& response){
        response.status = httplib::StatusCode::BadRequest_400;
    });

    server.Post("/licence", [](const httplib::Request& request, httplib::Response& response){
        std::vector<std::string> versions = GetEntries("versions.txt");
        std::vector<std::string> public_keys = GetEntries("public_keys.txt");

        const bool verified = Verify(request.body, public_keys, versions);
        if ( verified )
            std::println(std::cout, "VERIFIED: {}", request.body);
        else
            std::println(std::cout, "REJECTED: {}", request.body);

        response.body = "fisch";
        response.status = verified ? httplib::StatusCode::OK_200 : httplib::StatusCode::BadRequest_400;
    });
    
    server.listen("0.0.0.0", 8080);
    return 0;
}