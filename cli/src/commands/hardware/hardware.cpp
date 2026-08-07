#include "../../include/commands.hpp"
#include <iostream>
#include <windows.h>
#include <iomanip>
#include <string>
#include "../../include/colors.hpp"

void hardware()
{
    scanCPU();
    scanMemory();
    scanStorage();
}