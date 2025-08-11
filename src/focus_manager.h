#pragma once

#include <vector>
#include <string>
#include <Windows.h>

namespace XivInputStandalone {
    class FocusManager {
    public:
        FocusManager();
        ~FocusManager();

        FocusManager(const FocusManager&) = delete;
        FocusManager& operator = (const FocusManager&) = delete;

        void update();
        std::wstring getWindowTitle(HWND hwnd);
        void addInclusion(std::wstring windowTitle);
        bool shouldEnable{false};

        std::wstring getLastTitle() const;

    private:

        std::wstring lastTitle;
        std::vector<std::wstring> validWindowTitles;

    };
}