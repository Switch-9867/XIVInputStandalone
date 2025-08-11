#pragma once

#include <WinUser.h>

namespace XivInputStandalone
{

    struct VirtualKeyEvent
    {

        public:
        int keyCode;
        bool isKeyDown;

        static VirtualKeyEvent FromKeyboardEvent(KBDLLHOOKSTRUCT* pkbhs, WPARAM wParam);
        static VirtualKeyEvent FromMouseEvent(MSLLHOOKSTRUCT* pmhs, WPARAM wParam);
    };

}