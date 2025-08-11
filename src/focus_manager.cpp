#include "focus_manager.h"

#include <algorithm>
#include <cctype>
#include <cwctype>


namespace XivInputStandalone {

    FocusManager::FocusManager()
    {

    }

    FocusManager::~FocusManager()
    {

    }

    void FocusManager::update()
    {
        if (validWindowTitles.empty()) return;

        HWND hwnd = GetForegroundWindow();
        std::wstring windowTitle = getWindowTitle(hwnd);

        if (windowTitle == lastTitle) return;
        lastTitle = windowTitle;

        std::transform(windowTitle.begin(), windowTitle.end(), windowTitle.begin(),
                       [](wchar_t c) { return std::towlower(c); });

        shouldEnable = false;
        for (auto& inclusion : validWindowTitles) {
            if (windowTitle.find(inclusion) != std::wstring::npos) {
                shouldEnable = true;
                break;
            }
        }
    }

    std::wstring FocusManager::getWindowTitle(HWND hwnd)
    {
        if (!hwnd) return std::wstring();

        wchar_t title[256];
        int len = GetWindowText(hwnd, title, sizeof(title) / sizeof(title[0]));

        if (len > 0) return std::wstring(title, len);
        return std::wstring();
    }

    void FocusManager::addInclusion(std::wstring inclusion)
    {
        std::wstring lower = inclusion;
        std::transform(lower.begin(), lower.end(), lower.begin(),
                       [](wchar_t c) { return std::towlower(c); });

        validWindowTitles.push_back(lower);
    }

    std::wstring FocusManager::getLastTitle() const
    {
        return lastTitle;
    };
}