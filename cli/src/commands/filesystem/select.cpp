#include "../../include/commands.hpp"

#include <cstdio>
#include <string>

#if defined(__APPLE__) || defined(__linux__)

namespace {

std::string trimTrailingNewlines(std::string value)
{
    while (!value.empty() && (value.back() == '\n' || value.back() == '\r')) {
        value.pop_back();
    }
    return value;
}

std::string readCommandOutput(const char* command)
{
    // Every command below is a fixed string: no user-controlled value is put
    // into a shell command.
    FILE* pipe = popen(command, "r");
    if (pipe == nullptr) {
        return {};
    }

    std::string output;
    char buffer[512];
    while (std::fgets(buffer, sizeof(buffer), pipe) != nullptr) {
        output += buffer;
    }
    pclose(pipe);
    return trimTrailingNewlines(output);
}

} // namespace

#endif

#if defined(_WIN32)

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <commdlg.h>

#include <array>

namespace {

std::string wideToUtf8(const wchar_t* text)
{
    if (text == nullptr || *text == L'\0') {
        return {};
    }

    const int required = WideCharToMultiByte(
        CP_UTF8, 0, text, -1, nullptr, 0, nullptr, nullptr);
    if (required <= 1) {
        return {};
    }

    std::string result(static_cast<std::size_t>(required), '\0');
    WideCharToMultiByte(
        CP_UTF8, 0, text, -1, result.data(), required, nullptr, nullptr);
    result.pop_back(); // Remove the terminating null written by the API.
    return result;
}

} // namespace

std::string selectFile()
{
    // 32 KiB supports long Windows paths, not just the legacy MAX_PATH limit.
    std::array<wchar_t, 32768> path{};

    OPENFILENAMEW dialog{};
    dialog.lStructSize = sizeof(dialog);
    dialog.lpstrFile = path.data();
    dialog.nMaxFile = static_cast<DWORD>(path.size());
    dialog.lpstrFilter = L"All files\0*.*\0\0";
    dialog.nFilterIndex = 1;
    dialog.Flags = OFN_EXPLORER | OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST |
                   OFN_HIDEREADONLY | OFN_NOCHANGEDIR;

    return GetOpenFileNameW(&dialog) ? wideToUtf8(path.data()) : std::string{};
}

#elif defined(__APPLE__)

std::string selectFile()
{
    // osascript is included with macOS.  It presents the native NSOpenPanel
    // without requiring this source file to be compiled as Objective-C++.
    return readCommandOutput(
        "osascript -e 'POSIX path of (choose file with prompt \"Select a file\")' "
        "2>/dev/null");
}

#elif defined(__linux__)

std::string selectFile()
{
    // zenity uses the GTK desktop dialog and is suitable for Ubuntu 22.04+,
    // Linux Mint, Rocky Linux 7+, and Raspberry Pi OS on Raspberry Pi 5.
    // kdialog is used only when zenity is unavailable on a KDE desktop.
    return readCommandOutput(
        "if command -v zenity >/dev/null 2>&1; then "
        "zenity --file-selection --title='Select a file'; "
        "elif command -v kdialog >/dev/null 2>&1; then "
        "kdialog --getopenfilename ''; fi 2>/dev/null");
}

#else

std::string selectFile()
{
    return {};
}

#endif