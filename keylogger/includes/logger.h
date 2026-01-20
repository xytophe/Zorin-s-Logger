#ifndef LOGGER_H
#define LOGGER_H

#include <stdio.h>
#include <windows.h>
#include "config.h"

extern FILE* g_logFile;
extern char g_logFileName[MAX_PATH];

BOOL Logger_Init(void);
void Logger_WriteBuffer(void);
void Logger_Close(void);
void Logger_GetActiveWindowInfo(char* windowTitle, char* processName, int titleSize, int procSize);

#endif