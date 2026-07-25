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

    // 첫 번째 인자 문자열을 std::string으로 변환하여 비교
    std::string command = argv[1];

    if (command == "-v" || command == "--version") {
        std::cout << "Ozone ver." << PROGRAM_VERSION << std::endl;

    }
    else if (command == "--shutdown" || command == "-off") {
        std::cout << "Ozone CLI off." << std::endl;
        // stop 관련 작업 수행
    }
    else if (command == "--help" || command == "-help") {
        
    }

    else {
        std::cout << "Unknown command: " << command << std::endl;
    }

    return 0;
}