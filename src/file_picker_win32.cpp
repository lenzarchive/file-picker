#include "file_picker_win32.h"

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <commdlg.h>
#include <cstring>

bool Win32FilePicker::show() {
    std::vector<char> buf(32768, '\0');
    size_t copyLen = fileName.size() < buf.size() - 1 ? fileName.size() : buf.size() - 1;
    std::memcpy(buf.data(), fileName.data(), copyLen);

    std::string filter;
    if (!patterns.empty()) {
        std::string joined;
        for (std::string const& p : patterns) {
            if (!joined.empty())
                joined += ';';
            joined += p;
        }
        filter += "Supported files";
        filter.push_back('\0');
        filter += joined;
        filter.push_back('\0');
    }
    filter += "All files";
    filter.push_back('\0');
    filter += "*.*";
    filter.push_back('\0');
    filter.push_back('\0');

    OPENFILENAMEA ofn;
    std::memset(&ofn, 0, sizeof(ofn));
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = GetForegroundWindow();
    ofn.lpstrFilter = filter.data();
    ofn.lpstrFile = buf.data();
    ofn.nMaxFile = (DWORD) buf.size();
    ofn.lpstrTitle = title.empty() ? nullptr : title.c_str();
    ofn.Flags = OFN_EXPLORER | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;
    BOOL ok;
    if (mode == Mode::SAVE) {
        ofn.Flags |= OFN_OVERWRITEPROMPT;
        ok = GetSaveFileNameA(&ofn);
    } else {
        ofn.Flags |= OFN_FILEMUSTEXIST;
        ok = GetOpenFileNameA(&ofn);
    }
    if (!ok)
        return false;
    pickedFile = buf.data();
    for (auto& c : pickedFile)
        if (c == '\\')
            c = '/';
    return true;
}
