#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <filesystem>
#include "version.h"
#include "include/colors.hpp"
#include "include/commands.hpp"

namespace fs = std::filesystem;

#ifdef _WIN32
#include <windows.h>
#endif

int main(int argc, char* argv[]) {
#ifdef _WIN32
    // Windows 콘솔 UTF-8 설정
    SetConsoleOutputCP(CP_UTF8);
    setvbuf(stdout, nullptr, _IOFBF, 1024);
#endif

    // 인자가 프로그램 이름(1개)만 들어온 경우
    if (argc < 2) {
        std::cout << "Usage: " << " ozone [arg]" << std::endl;
        return 1;
    }


    std::string command = argv[1];

    if (command == "-v" || command == "--version" || command == "version") {
        std::cout << "Ozone ver. " << PROGRAM_VERSION << std::endl;

    }
    else if (command == "--shutdown" || command == "off") {
        std::cout << "Ozone CLI off." << std::endl;
        // stop 관련 작업 수행
    }
    else if (command == "--help" || command == "-help") {
        std::cout << "Ozone CLI - A smart assistant for your computer.\n\n"
                     "CLI(Powershell, bash, zsh, cmd) command usage : ozone [function] [arguments]\n\n"
                     "[function]\n"
                     "  solve : can call the solving system for networks, hardware, and other problems.\n\n"
                     "[argument]\n"
                     "  -v, --version : can see your ozone version.\n"
                     "  --shutdown, -off : stop the ozone process.\n"
                     "  --help, -help : showing many arguments and commands."<< std::endl;
    }

    else if (command == "hardware" || command == "--hardware") {
        if(argc == 2)
        {
            hardware();
        }
        else if(strcmp(argv[2], "cpu") == 0)
        {
            scanCPU();
        }
        else if(strcmp(argv[2], "storage") == 0 || strcmp(argv[2], "disk") == 0)
        {
            scanStorage();
        }
        else if(strcmp(argv[2], "memory") == 0 || strcmp(argv[2], "ram") == 0)
        {
            scanMemory();
        }
    }


    else if (command == "detect" || command == "-detect" ) {
        if(argc == 2)
        {
            detect();
        }
        else if(strcmp(argv[2], "malware") == 0 || strcmp(argv[2], "virus") == 0)
        {
            scanMalware();
        }
        else if(strcmp(argv[2], "registry") == 0 || strcmp(argv[2], "registry") == 0)
        {
            scanRegistry();
        }
        else if(strcmp(argv[2], "performance") == 0 || strcmp(argv[2], "issue") == 0)
        {
            scanPerformanceIssues();
        }
        else if(strcmp(argv[2], "bluescreen") == 0 || strcmp(argv[2], "freeze") == 0)
        {
            bluescreen();
        }
        else if(strcmp(argv[2], "request") == 0 || strcmp(argv[2], "nonrequest") == 0) {
            non_request();
        }
    }

    else if (command == "file" || command == "filesystem" || command == "fs")
    {
        if (argc == 2)
        {
            scanThisDirectory();
        }
        else if (strcmp(argv[2], "--select") == 0)
        {
            std::string selected = selectFile();

            if (!selected.empty())
                scanFile(fs::path(selected));
        }
        else
        {
            fs::path target = argv[2];

            if (!fs::exists(target))
            {
                std::cout << "Path does not exist.\n";
            }
            else if (fs::is_directory(target))
            {
                scanDirectory(target);
            }
            else if (fs::is_regular_file(target))
            {
                scanFile(target);
            }
            else
            {
                std::cout << "Unsupported filesystem object.\n";
            }
        }
    }

    else {
        std::cout << "Unknown command: " << command << std::endl;
    }

    return 0;
}