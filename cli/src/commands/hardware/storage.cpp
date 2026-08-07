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

void scanStorage()
{
    std::cout << "Ozone Hardware Information\n\n";


    // Storage
    std::cout << "[Storage]\n";

    DWORD drives = GetLogicalDrives();

    for(char letter = 'A'; letter <= 'Z'; letter++)
    {
        // 드라이브 존재 확인
        if(drives & (1 << (letter - 'A')))
        {
            std::string path;
            path += letter;
            path += ":\\";


            ULARGE_INTEGER freeBytes;
            ULARGE_INTEGER totalBytes;


            if(GetDiskFreeSpaceExA(
                path.c_str(),
                &freeBytes,
                &totalBytes,
                nullptr))
            {
                double disk =
                    totalBytes.QuadPart
                    / 1024.0 / 1024.0 / 1024.0;

                double free =
                    freeBytes.QuadPart
                    / 1024.0 / 1024.0 / 1024.0;


                std::cout << letter << ":\n";

                std::cout << " Total : "
                          << disk
                          << " GB\n";

                std::cout << " Free  : "
                          << free
                          << " GB\n\n";
            }
        }
    }


    std::cout 
        << GREEN 
        << "[OZONE] "
        << RESET
        << "Hardware scan completed.\n";
}