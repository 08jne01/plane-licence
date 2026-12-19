#include <httplib.h>
#include <iostream>
#include <fstream>
#include <licence/Common.h>

std::vector<std::string> GetEntries(const char* file_path)
{
    std::ifstream file(file_path);

    if ( ! file.is_open() )
    {
        
        printf("ERROR: opening %s\n", file_path);
        return {};
    }

    std::vector<std::string> entries;
    std::string string;
    while ( std::getline(file, string) )
    {
        entries.emplace_back(string);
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

        const bool verified = VerifyServer(request.body, public_keys, versions);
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