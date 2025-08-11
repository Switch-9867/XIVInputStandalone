#include "keybind_manager.h"

#include "keybind.h"
#include "focus_manager.h"
#include "main_window.h"
#include "virtual_key_event.h"

#include <stdexcept>
#include <QStatusBar>

namespace XivInputStandalone {

    KeybindManager* KeybindManager::g_this = nullptr;

    KeybindManager::KeybindManager(FocusManager *focusManager, MainWindow *mainWindow) : focusManager{ focusManager }, mainWindow {mainWindow}
    {
        if (g_this) throw std::runtime_error("KeybindManager hook can only be created once.");
        g_this = this;

        createWindowsHooks();
    }

    KeybindManager::~KeybindManager()
    {
        if (hKeyboardHook) UnhookWindowsHookEx(hKeyboardHook); 
        if (hMouseHook) UnhookWindowsHookEx(hMouseHook);
        g_this = nullptr; // clean up the static pointer
    }

    LRESULT CALLBACK KeybindManager::StaticKeyboardProc(int nCode, WPARAM wParam, LPARAM lParam) {
        // call the real member function on our instance
        if (g_this) return g_this->processInputEvent(nCode, wParam, lParam, HookType::Keyboard);

        // if our instance doesnt exist pass the event along
        return CallNextHookEx(nullptr, nCode, wParam, lParam);
    }

    LRESULT CALLBACK KeybindManager::StaticMouseProc(int nCode, WPARAM wParam, LPARAM lParam) {
        // call the real member function on our instance
        if (g_this) return g_this->processInputEvent(nCode, wParam, lParam, HookType::Mouse);

        // if our instance doesnt exist pass the event along
        return CallNextHookEx(nullptr, nCode, wParam, lParam);
    }

    void KeybindManager::createWindowsHooks() {
        // create the keyboard hook
        hKeyboardHook = SetWindowsHookEx(WH_KEYBOARD_LL, StaticKeyboardProc, GetModuleHandle(NULL), 0);
        hMouseHook = SetWindowsHookEx(WH_MOUSE_LL, StaticMouseProc, GetModuleHandle(NULL), 0);

        if (!hKeyboardHook) throw std::runtime_error("Failed to set keyboard hook.");
        if (!hMouseHook) throw std::runtime_error("Failed to set mouse hook.");
    }

    LRESULT KeybindManager::processInputEvent(int nCode, WPARAM wParam, LPARAM lParam, HookType hookType) {
        if (nCode == HC_ACTION) {

            VirtualKeyEvent keyEvent;

            if(hookType == HookType::Keyboard){
                auto* pkbhs = reinterpret_cast<KBDLLHOOKSTRUCT*>(lParam);
                const QString message = QString::fromStdString( std::format("Key pressed: {}", pkbhs->vkCode));
                mainWindow->statusBar()->showMessage(message, 1000);

                keyEvent = VirtualKeyEvent::FromKeyboardEvent(pkbhs, wParam);
                return CallNextHookEx(hKeyboardHook, nCode, wParam, lParam);
            }
            else if(hookType == HookType::Mouse){
                auto* pmhs = reinterpret_cast<MSLLHOOKSTRUCT*>(lParam);
                const QString message = QString::fromStdString("A mouse button was pressed");
                mainWindow->statusBar()->showMessage(message, 1000);

                keyEvent = VirtualKeyEvent::FromMouseEvent(pmhs, wParam);
                return CallNextHookEx(hMouseHook, nCode, wParam, lParam);
            }
            else{
                return CallNextHookEx(nullptr, nCode, wParam, lParam);
            }

        }

        // If nCode != HC_ACTION, always pass it along
        return CallNextHookEx(nullptr, nCode, wParam, lParam);
    }

    void KeybindManager::update()
    {
        // if (!isEnabled) return;
        // if (keybinds.empty()) return;
        // if (!focusManager->shouldEnable) return;

        // for (auto& keybind : keybinds) {
        //     if (keybind.isEnabled) {
        //         keybind.update();
        //     }
        // }
    }
    
    void KeybindManager::createKeybind(int sourceKey, int destinationKey)
    {
        auto kb = Keybind::createKeybind();
        kb.sourceKey = sourceKey;
        kb.destinationKey = destinationKey;

        keybinds.push_back(std::move(kb));
    }
    
    std::vector<Keybind> KeybindManager::loadKeybindsFromFile()
    {
        return std::vector<Keybind>();
    }
}