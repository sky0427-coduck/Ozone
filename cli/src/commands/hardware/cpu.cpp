#include "../../include/commands.hpp"
#include <iostream>
#include <windows.h>
#include <iomanip>
#include <string>

#define GREEN "\033[32m"
#define RED   "\033[31m"
#define YELLOW "\033[33m"
#define BLUE  "\033[34m"
#define RESET "\033[0m"

void scanCPU()
{
    std::cout << "Ozone Hardware Information\n\n";

    // CPU
    SYSTEM_INFO sysInfo;
    GetSystemInfo(&sysInfo);

    std::cout << "[CPU]\n";
    std::cout << "Threads : "
              << sysInfo.dwNumberOfProcessors
              << "\n\n";

    std::cout
        << GREEN
        << "[OZONE] "
        << RESET
        << "Hardware scan completed.\n";
}