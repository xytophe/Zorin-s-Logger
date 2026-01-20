#ifndef CONFIG_H
#define CONFIG_H

#include <windows.h>
#include <time.h>
#include <stdio.h>

#define BUFFER_SIZE 1024
#define INTERVAL_SECONDS 10
#define AES_KEY_SIZE 32
#define MAX_LOG_PATH 512
#define MAX_WINDOW_TITLE 256
#define MAX_PROCESS_NAME 256

extern const BYTE ENCRYPTION_KEY[AES_KEY_SIZE];

extern HHOOK g_hKeyHook;
extern HWND g_hWnd;
extern char g_keyBuffer[BUFFER_SIZE];
extern int g_bufferIndex;
extern time_t g_lastKeypressTime;
extern time_t g_intervalStartTime;
extern struct tm g_intervalStartStruct;
extern char g_executablePath[MAX_PATH];
extern BOOL g_shiftPressed;
extern BOOL g_ctrlPressed;
extern BOOL g_altPressed;
extern BOOL g_winPressed;
extern char g_currentWindowTitle[MAX_WINDOW_TITLE];
extern char g_currentProcessName[MAX_PROCESS_NAME];
extern HWND g_lastActiveWindow;

#endif