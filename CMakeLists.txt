cmake_minimum_required (VERSION 3.20)

project(plane-licence DESCRIPTION "raylib-template")

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(HTTPLIB_USE_OPENSSL_IF_AVAILABLE OFF CACHE INTERNAL "" FORCE)

add_library(monocypher STATIC 
    "${CMAKE_CURRENT_SOURCE_DIR}/ext/Monocypher/src/monocypher.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/ext/Monocypher/src/optional/monocypher-ed25519.c"
)
target_include_directories(monocypher 
    PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/ext/Monocypher/src"
    INTERFACE 
    "${CMAKE_CURRENT_SOURCE_DIR}/ext/Monocypher/src"
    "${CMAKE_CURRENT_SOURCE_DIR}/ext/Monocypher/src/optional"
)

include(FetchContent)
FetchContent_Declare(
    cpp-httplib
    GIT_REPOSITORY "https://github.com/yhirose/cpp-httplib.git"
    GIT_TAG v0.70.0
    SYSTEM
)
FetchContent_MakeAvailable(cpp-httplib)

set(HWINFO_STATIC ON CACHE INTERNAL "" FORCE)

include(FetchContent)
FetchContent_Declare(
    hwinfo
    GIT_REPOSITORY "https://github.com/lfreist/hwinfo.git"
    GIT_TAG main
    SYSTEM
)
FetchContent_MakeAvailable(hwinfo)

if ( NOT TARGET nlohmann_json::nlohmann_json )

    FetchContent_Declare(
        json
        GIT_REPOSITORY "https://github.com/nlohmann/json.git"
        GIT_TAG v3.12.0
        SYSTEM
    )
    FetchContent_MakeAvailable(json)
endif()



# include(FetchContent)
# FetchContent_Declare(
#     cpr 
#     GIT_REPOSITORY https://github.com/libcpr/cpr.git
#     GIT_TAG v1.5.1
#     SYSTEM
# )
# FetchContent_MakeAvailable(cpr)

#https://github.com/lfreist/hwinfo.git

add_library( obfusheader INTERFACE )
target_include_directories(obfusheader INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/ext/obfusheader/include" "${CMAKE_CURRENT_SOURCE_DIR}/ext/Obfuscate")

# Executable
file(GLOB_RECURSE source_list "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c" "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp" )
file(GLOB_RECURSE headers_list "${CMAKE_CURRENT_SOURCE_DIR}/src/*.h" "${CMAKE_CURRENT_SOURCE_DIR}/src/*.hpp" )

file(GLOB_RECURSE source_shared_list "${CMAKE_CURRENT_SOURCE_DIR}/src-shared/*.c" "${CMAKE_CURRENT_SOURCE_DIR}/src-shared/*.cpp" )
add_library( licence STATIC ${source_shared_list} )
target_include_directories( licence INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/src-shared" )


target_link_libraries(licence 
    PRIVATE 
    monocypher 
    lfreist-hwinfo::hwinfo 
    nlohmann_json::nlohmann_json 
    httplib 
    PUBLIC
    obfusheader 
)

if (MSVC)
    target_link_libraries(licence PRIVATE bcrypt)
endif()

add_executable( plane-licence ${source_list} )
target_link_libraries( plane-licence PRIVATE httplib licence obfusheader )


file(GLOB_RECURSE licence_source_list "${CMAKE_CURRENT_SOURCE_DIR}/src-licence/*.c" "${CMAKE_CURRENT_SOURCE_DIR}/src-licence/*.cpp" )
add_executable( licence-gen ${licence_source_list} )
target_link_libraries(licence-gen PRIVATE httplib licence obfusheader )

set_property(TARGET plane-licence PROPERTY CXX_STANDARD 23)
set_property(TARGET plane-licence PROPERTY C_STANDARD 17)

set_property(TARGET licence-gen PROPERTY CXX_STANDARD 23)
set_property(TARGET licence-gen PROPERTY C_STANDARD 17)

set_property(TARGET licence PROPERTY CXX_STANDARD 23)
set_property(TARGET licence PROPERTY C_STANDARD 17)