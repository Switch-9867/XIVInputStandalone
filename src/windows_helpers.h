#pragma once

#include <windows.h>
#include <vector>
#include <string>


namespace XivInputStandalone{

    class WindowsHelpers{

        public:
        static std::vector<std::wstring> getAllWindowTitles();
        static std::vector<std::wstring> getAllProcessExeNames();
        static std::wstring getActiveWindowTitle();
        static std::wstring getActiveExeName();
    };
}