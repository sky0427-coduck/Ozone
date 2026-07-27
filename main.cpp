#include <iostream>
#include <string>
#include "version.h"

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
        std::cout << "사용법: " << argv[0] << " [인자값]" << std::endl;
        return 1;
    }


    std::string command = argv[1];

    if (command == "-v" || command == "--version") {
        std::cout << "Ozone ver." << PROGRAM_VERSION << std::endl;

    }
    else if (command == "--shutdown" || command == "-off") {
        std::cout << "Ozone CLI off." << std::endl;
        // stop 관련 작업 수행
    }
    else if (command == "--help" || command == "-help") {
        std::cout << "Ozone CLI is existed for you to use computers smart and efficiency.\n"
                     "CLI(Powershell, bash, zsh, cmd) command usage : ozone [function] [arguments]\n"
                     "[function]\n"
                     "  solve : cam call solving system about networks, hardware and other various problems.\n\n"
                     "[argument]\n"
                     "  -v, --version : can see your ozone version.\n"
                     "  --shutdown, -off : stop the ozone process.\n"
                     "  --help, -help : showing many arguments and commands."<< std::endl;
    }

    else {
        std::cout << "Unknown command: " << command << std::endl;
    }

    return 0;
}