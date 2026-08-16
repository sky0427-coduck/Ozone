#pragma once
#include <filesystem>
namespace fs = std::filesystem;
void hardware();
void scanCPU();
void scanMemory();
void scanStorage();

void detect();
void scanMalware();
void scanRegistry();
void scanPerformanceIssues();
void bluescreen();
void non_request();

void scanThisDirectory();
void scanDirectory(const fs::path& path);
void scanFile(const fs::path& path);

std::string selectFile();

