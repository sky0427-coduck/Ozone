#include <filesystem>
#include <iostream>
#include <string>

namespace fs = std::filesystem;

using namespace std;

void scanFile(const fs::path& path)
{
    cout << "========== FILE ==========\n";
    cout << "Name : " << path.filename().string() << '\n';
    cout << "Path : " << fs::absolute(path).string() << '\n';
    cout << "Size : " << fs::file_size(path) << " bytes\n";
    cout << "Extension : " << path.extension().string() << '\n';
}

void scanDirectory(const fs::path& path)
{
    cout << "======= DIRECTORY ========\n";
    cout << "Name : " << path.filename().string() << '\n';
    cout << "Path : " << fs::absolute(path).string() << '\n';

    for (const auto& entry : fs::directory_iterator(path))
    {
        cout << entry.path().filename().string();

        if (entry.is_directory())
            cout << " [DIR]";
        else if (entry.is_regular_file())
            cout << " [FILE]";

        cout << '\n';
    }
}

void scanThisDirectory()
{
    scanDirectory(fs::current_path());
}