#include <windows.h>
#include <wincrypt.h>
#include <stdio.h>
#include <string.h>
#include "../includes/config.h"
#include "../includes/crypto.h"

HCRYPTPROV g_hCryptProv = 0;
HCRYPTKEY g_hKey = 0;

BOOL Crypto_Init(void) {
    if (!CryptAcquireContext(&g_hCryptProv, NULL, NULL, PROV_RSA_AES, CRYPT_VERIFYCONTEXT)) {
        return FALSE;
    }
    
    struct {
        BLOBHEADER hdr;
        DWORD keySize;
        BYTE keyData[AES_KEY_SIZE];
    } keyBlob;
    
    keyBlob.hdr.bType = PLAINTEXTKEYBLOB;
    keyBlob.hdr.bVersion = CUR_BLOB_VERSION;
    keyBlob.hdr.reserved = 0;
    keyBlob.hdr.aiKeyAlg = CALG_AES_256;
    keyBlob.keySize = AES_KEY_SIZE;
    memcpy(keyBlob.keyData, ENCRYPTION_KEY, AES_KEY_SIZE);
    
    if (!CryptImportKey(g_hCryptProv, (BYTE*)&keyBlob, sizeof(keyBlob), 0, 0, &g_hKey)) {
        CryptReleaseContext(g_hCryptProv, 0);
        g_hCryptProv = 0;
        return FALSE;
    }
    
    return TRUE;
}

void Crypto_Cleanup(void) {
    if (g_hKey) {
        CryptDestroyKey(g_hKey);
        g_hKey = 0;
    }
    if (g_hCryptProv) {
        CryptReleaseContext(g_hCryptProv, 0);
        g_hCryptProv = 0;
    }
}

BOOL Crypto_EncryptAndWrite(FILE* file, const char* data, int dataLen) {
    if (!file || dataLen <= 0) {
        return FALSE;
    }
    
    DWORD encryptedLen = dataLen;
    BYTE* encryptedData = (BYTE*)malloc(dataLen + 256);
    if (!encryptedData) {
        return FALSE;
    }
    
    memcpy(encryptedData, data, dataLen);
    
    if (!CryptEncrypt(g_hKey, 0, TRUE, 0, encryptedData, &encryptedLen, dataLen + 256)) {
        free(encryptedData);
        return FALSE;
    }
    
    fwrite(&encryptedLen, sizeof(DWORD), 1, file);
    fwrite(encryptedData, 1, encryptedLen, file);
    fflush(file);
    
    free(encryptedData);
    return TRUE;
}