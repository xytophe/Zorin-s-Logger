#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "../includes/config.h"
#include "../includes/utils.h"
#include "../includes/logger.h"
#include "../includes/crypto.h"
#include "../includes/keyboard.h"

void Utils_HexEncode(const char* input, char* output) {
    const char hexChars[] = "0123456789ABCDEF";
    size_t i = 0, j = 0;
    
    while (input[i]) {
        unsigned char c = (unsigned char)input[i];
        output[j++] = hexChars[(c >> 4) & 0xF];
        output[j++] = hexChars[c & 0xF];
        i++;
    }
    output[j] = '\0';
}