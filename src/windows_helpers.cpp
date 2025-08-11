#include "windows_helpers.h"

#include <windows.h>
#include <psapi.h> // Required for GetModuleFileNameEx
#include <vector>
#include <string>
#include <algorithm> // Required for std::find

namespace XivInputStandalone
{
    // Callback for retrieving window TITLES
    BOOL CALLBACK EnumWindowTitlesProc(HWND hwnd, LPARAM lParam)
    {
        auto* windowTitles = reinterpret_cast<std::vector<std::wstring>*>(lParam);

        const int titleLength = GetWindowTextLength(hwnd);
        if (!IsWindowVisible(hwnd) || titleLength == 0) {
            return TRUE; // Continue
        }

        // Create a buffer long enough for the title and the null terminator
        std::wstring title(titleLength, L'\0');
        
        // Get the window text and add it to our list
        GetWindowTextW(hwnd, &title[0], titleLength + 1);
        windowTitles->push_back(title);

        return TRUE; // Continue enumeration
    }

    // Callback for retrieving process EXECUTABLE NAMES
    BOOL CALLBACK EnumProcessExeNamesProc(HWND hwnd, LPARAM lParam)
    {
        auto* exeNames = reinterpret_cast<std::vector<std::wstring>*>(lParam);

        if (!IsWindowVisible(hwnd) || GetWindowTextLength(hwnd) == 0) {
            return TRUE; // Continue
        }

        DWORD processId;
        GetWindowThreadProcessId(hwnd, &processId);

        HANDLE hProcess = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, processId);
        if (hProcess != NULL)
        {
            WCHAR exePath[MAX_PATH];
            if (GetModuleFileNameExW(hProcess, NULL, exePath, MAX_PATH))
            {
                std::wstring fullPath(exePath);
                size_t lastSlash = fullPath.find_last_of(L"\\/");
                if (lastSlash != std::wstring::npos)
                {
                    std::wstring exeName = fullPath.substr(lastSlash + 1);

                    // Add the name only if it's not already in the list to get unique names
                    if (std::find(exeNames->begin(), exeNames->end(), exeName) == exeNames->end())
                    {
                        exeNames->push_back(exeName);
                    }
                }
            }
            CloseHandle(hProcess);
        }

        return TRUE; // Continue enumeration
    }

    // Public function to get all visible window titles
    std::vector<std::wstring> WindowsHelpers::getAllWindowTitles()
    {
        std::vector<std::wstring> windowTitles;
        EnumWindows(EnumWindowTitlesProc, reinterpret_cast<LPARAM>(&windowTitles));
        return windowTitles;
    }

    // Public function to get all unique executable names associated with visible windows
    std::vector<std::wstring> WindowsHelpers::getAllProcessExeNames()
    {
        std::vector<std::wstring> exeNames;
        EnumWindows(EnumProcessExeNamesProc, reinterpret_cast<LPARAM>(&exeNames));
        return exeNames;
    }

    // Gets the title of the currently active foreground window.
    std::wstring WindowsHelpers::getActiveWindowTitle()
    {
        HWND hwnd = GetForegroundWindow();
        if (hwnd == NULL) {
            return L"";
        }

        const int titleLength = GetWindowTextLength(hwnd);
        if (titleLength == 0) {
            return L"";
        }

        std::wstring title(titleLength, L'\0');
        GetWindowTextW(hwnd, &title[0], titleLength + 1);
        return title;
    }

    // Gets the executable name of the currently active foreground window.
    std::wstring WindowsHelpers::getActiveExeName()
    {
        HWND hwnd = GetForegroundWindow();
        if (hwnd == NULL) {
            return L"";
        }

        DWORD processId;
        GetWindowThreadProcessId(hwnd, &processId);

        HANDLE hProcess = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, processId);
        if (hProcess == NULL) {
            return L"";
        }

        WCHAR exePath[MAX_PATH];
        std::wstring exeName = L"";
        if (GetModuleFileNameExW(hProcess, NULL, exePath, MAX_PATH))
        {
            std::wstring fullPath(exePath);
            size_t lastSlash = fullPath.find_last_of(L"\\/");
            if (lastSlash != std::wstring::npos) {
                exeName = fullPath.substr(lastSlash + 1);
            }
        }

        CloseHandle(hProcess);
        return exeName;
    }
}