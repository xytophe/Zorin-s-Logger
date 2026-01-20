#ifndef KEYBOARD_H
#define KEYBOARD_H

#include <windows.h>

LRESULT CALLBACK Keyboard_HookProc(int nCode, WPARAM wParam, LPARAM lParam);

char* Keyboard_VKCodeToChar(DWORD vkCode);
BOOL Keyboard_InstallHook(HINSTANCE hInstance);
void Keyboard_UninstallHook(void);

#endif