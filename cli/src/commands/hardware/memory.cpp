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

void scanMemory()
{
    std::cout << "Ozone Hardware Information\n\n";

    // RAM
    MEMORYSTATUSEX mem;
    mem.dwLength = sizeof(mem);

    GlobalMemoryStatusEx(&mem);

    double total =
        mem.ullTotalPhys / 1024.0 / 1024.0 / 1024.0;

    double used =
        (mem.ullTotalPhys - mem.ullAvailPhys)
        / 1024.0 / 1024.0 / 1024.0;


    std::cout << "[Memory]\n";
    std::cout << std::fixed << std::setprecision(1);

    std::cout << "Total : "
              << total
              << " GB\n";

    std::cout << "Used  : "
              << used
              << " GB\n\n";


    std::cout
        << GREEN
        << "[OZONE] "
        << RESET
        << "Hardware scan completed.\n";
}