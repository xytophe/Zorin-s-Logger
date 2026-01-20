#ifndef CRYPTO_H
#define CRYPTO_H

#include <windows.h>
#include <wincrypt.h>

extern HCRYPTPROV g_hCryptProv;
extern HCRYPTKEY g_hKey;

BOOL Crypto_Init(void);
void Crypto_Cleanup(void);
BOOL Crypto_EncryptAndWrite(FILE* file, const char* data, int dataLen);

#endif