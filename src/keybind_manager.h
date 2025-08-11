#pragma once

#include "keybind.h"
#include "focus_manager.h"

#include <vector>

namespace XivInputStandalone {

    class MainWindow;

    enum HookType{
        Keyboard,
        Mouse,
    };

    class KeybindManager {
    public:
        KeybindManager(FocusManager* focusManager, MainWindow* mainWindow);
        ~KeybindManager();

        KeybindManager(const KeybindManager&) = delete;
        KeybindManager& operator = (const KeybindManager&) = delete;
        
        void createKeybind(int sourceKey, int destinationKey);
        
        void update();
        
        std::vector<Keybind> loadKeybindsFromFile();
        
        FocusManager* focusManager;
        
        private:

        MainWindow *mainWindow;

        void createWindowsHooks();

        // The actual function with your logic
        LRESULT processInputEvent(int nCode, WPARAM wParam, LPARAM lParam, HookType hookType);

        // Static "bridge" function that Windows will call
        static LRESULT CALLBACK StaticKeyboardProc(int nCode, WPARAM wParam, LPARAM lParam);
        static LRESULT CALLBACK StaticMouseProc(int nCode, WPARAM wParam, LPARAM lParam);

        // Stores the hook handle so we can unhook it later
        HHOOK hKeyboardHook{nullptr}; 
        HHOOK hMouseHook{nullptr}; 

        // Static pointer to our specific instance
        static KeybindManager* g_this; 

        bool isEnabled{true};
        std::vector<Keybind> keybinds;
    };
}