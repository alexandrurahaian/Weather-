cmake_minimum_required(VERSION 3.10)

project(CurlApp CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(CURL REQUIRED)
find_package(nlohmann_json REQUIRED)

add_executable(Weather++ main.cpp location.cpp weather.cpp)

target_link_libraries(Weather++ PRIVATE 
	CURL::libcurl
	nlohmann_json::nlohmann_json
)
if(NOT MSVC)
    # Forces GCC/Clang to completely strip the binary of all symbol tables and debug references
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -s -Wl,--gc-sections")
    add_compile_options(-ffunction-sections -fdata-sections)
endif()
