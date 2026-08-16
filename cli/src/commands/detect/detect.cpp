#include "../../include/commands.hpp"
#include <iostream>
#include <windows.h>
#include <iomanip>
#include <string>
#include "../../include/colors.hpp"

void detect()
{
    scanMalware();
    scanRegistry();
    scanPerformanceIssues();
    bluescreen();
    non_request();
}