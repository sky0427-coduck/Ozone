cmake_minimum_required(VERSION 4.2)
project(Ozone)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_FLAGS_RELEASE "-O3")
set(CMAKE_BUILD_TYPE Release)

# UTF-8 인코딩 설정 (Windows MinGW 대응)
if(MINGW)
    add_compile_options(-finput-charset=UTF-8 -fexec-charset=UTF-8)
elseif(MSVC)
    add_compile_options(/utf-8)
endif()

add_executable(ozone cli/src/main.cpp
        cli/src/commands/help.cpp
        cli/src/commands/info.cpp
        cli/src/commands/version.cpp
        cli/src/commands/hardware/hardware.cpp
        cli/src/include/commands.hpp
        cli/src/commands/ozoneshell.cpp
        cli/src/include/commands.hpp
        cli/src/include/colors.hpp
        cli/src/commands/hardware/cpu.cpp
        cli/src/commands/hardware/memory.cpp
        cli/src/commands/hardware/storage.cpp
        cli/src/commands/detect/detect.cpp
        cli/src/commands/detect/malware.cpp
        cli/src/commands/filesystem/scandir.cpp
        cli/src/commands/filesystem/select.cpp
)

file(READ "${CMAKE_CURRENT_SOURCE_DIR}/version.json" JSON_FILE_CONTENT)

string(JSON OZONE_VERSION GET "${JSON_FILE_CONTENT}" "OzoneVersion")

# Make OZONE_VERSION available to configure_file as @OzoneVersion@
set(OzoneVersion "${OZONE_VERSION}")

configure_file(
        "${CMAKE_CURRENT_SOURCE_DIR}/version.h.in"
        "${CMAKE_CURRENT_BINARY_DIR}/generated/version.h"
        @ONLY
)

target_include_directories(ozone PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/generated")

set_target_properties(ozone PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/bin"
        RUNTIME_OUTPUT_DIRECTORY_DEBUG "${CMAKE_SOURCE_DIR}/bin"
        RUNTIME_OUTPUT_DIRECTORY_RELEASE "${CMAKE_SOURCE_DIR}/bin"
)