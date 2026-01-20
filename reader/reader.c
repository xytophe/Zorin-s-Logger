#include <windows.h>
#include <wincrypt.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define AES_KEY_SIZE 32
#define MAX_PATH_LEN 512

static void print_last_error(const char *msg) {
    DWORD err = GetLastError();
    LPVOID lpMsgBuf;
    FormatMessageA(
        FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
        NULL, err, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
        (LPSTR)&lpMsgBuf, 0, NULL);
    fprintf(stderr, "%s: %lu - %s\n", msg, err, (lpMsgBuf ? (char*)lpMsgBuf : "Unknown error"));
    if (lpMsgBuf) LocalFree(lpMsgBuf);
}

static int hexchar_to_int(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

static int parse_hex_key(const char *hex, BYTE *out, size_t out_len) {
    size_t hexlen = strlen(hex);
    if (hexlen != out_len * 2) return 0;
    for (size_t i = 0; i < out_len; ++i) {
        int hi = hexchar_to_int(hex[2*i]);
        int lo = hexchar_to_int(hex[2*i + 1]);
        if (hi < 0 || lo < 0) return 0;
        out[i] = (BYTE)((hi << 4) | lo);
    }
    return 1;
}

void hex_to_ascii(const char* hex, char* ascii, size_t ascii_len) {
    size_t hex_len = strlen(hex);
    size_t i, j = 0;
    for (i = 0; i + 1 < hex_len && j < ascii_len - 1; i += 2) {
        int hi = hexchar_to_int(hex[i]);
        int lo = hexchar_to_int(hex[i+1]);
        if (hi < 0 || lo < 0) break;
        ascii[j++] = (char)((hi << 4) | lo);
    }
    ascii[j] = '\0';
}

int decrypt_file(const char* in_path, const char* out_path, HCRYPTKEY hKey) {
    FILE *fin = fopen(in_path, "rb");
    if (!fin) {
        perror("Cannot open input file");
        return 1;
    }
    FILE *fout = fopen(out_path, "wb");
    if (!fout) {
        perror("Cannot open output file");
        fclose(fin);
        return 1;
    }

    BOOL ok = FALSE;
    while (1) {
        DWORD encLen;
        if (fread(&encLen, sizeof(DWORD), 1, fin) != 1) {
            if (feof(fin)) { ok = TRUE; break; }
            perror("Error reading input file (size)");
            goto cleanup;
        }
        if (encLen == 0) continue;

        BYTE* buffer = (BYTE*)malloc(encLen + 16);
        if (!buffer) {
            fprintf(stderr, "Malloc failed for %lu bytes\n", (unsigned long)encLen);
            goto cleanup;
        }
        size_t readBytes = fread(buffer, 1, encLen, fin);
        if (readBytes != encLen) {
            fprintf(stderr, "Incomplete read: expected %lu encrypted bytes, got %lu\n",
                    (unsigned long)encLen, (unsigned long)readBytes);
            free(buffer);
            goto cleanup;
        }

        DWORD dwDataLen = encLen;
        if (!CryptDecrypt(hKey, 0, TRUE, 0, buffer, &dwDataLen)) {
            print_last_error("CryptDecrypt failed");
            free(buffer);
            goto cleanup;
        }

        if (dwDataLen > 0) {
            if (fwrite(buffer, 1, dwDataLen, fout) != dwDataLen) {
                perror("Error writing output file");
                free(buffer);
                goto cleanup;
            }
        }

        free(buffer);
    }

    printf("Decrypted: %s -> %s\n", in_path, out_path);

cleanup:
    fclose(fin);
    fclose(fout);
    return ok ? 0 : 1;
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_dir> AES256-key(64 hex)\n", argv[0]);
        return 1;
    }

    char input_dir_clean[MAX_PATH_LEN];
    strncpy(input_dir_clean, argv[1], MAX_PATH_LEN-1);
    input_dir_clean[MAX_PATH_LEN-1] = '\0';
    size_t len = strlen(input_dir_clean);
    if(len > 0 && (input_dir_clean[len-1] == '\\' || input_dir_clean[len-1] == '/'))
        input_dir_clean[len-1] = '\0';

    const char* key_hex = argv[2];
    BYTE key_data[AES_KEY_SIZE];
    if (!parse_hex_key(key_hex, key_data, AES_KEY_SIZE)) {
        fprintf(stderr, "Error: key must be an hexadecimal string of %d bytes (%d hex).\n", AES_KEY_SIZE, AES_KEY_SIZE*2);
        return 2;
    }

    HCRYPTPROV hProv = 0;
    HCRYPTKEY hKey = 0;

    if (!CryptAcquireContextA(&hProv, NULL, NULL, PROV_RSA_AES, CRYPT_VERIFYCONTEXT)) {
        print_last_error("CryptAcquireContextA failed");
        return 3;
    }

    size_t blob_size = sizeof(BLOBHEADER) + sizeof(DWORD) + AES_KEY_SIZE;
    BYTE* blob = (BYTE*)malloc(blob_size);
    if (!blob) {
        fprintf(stderr, "malloc failed\n");
        CryptReleaseContext(hProv, 0);
        return 4;
    }

    BLOBHEADER* hdr = (BLOBHEADER*)blob;
    hdr->bType = PLAINTEXTKEYBLOB;
    hdr->bVersion = CUR_BLOB_VERSION;
    hdr->reserved = 0;
    hdr->aiKeyAlg = CALG_AES_256;
    DWORD* pdwKeySize = (DWORD*)(blob + sizeof(BLOBHEADER));
    *pdwKeySize = AES_KEY_SIZE;
    memcpy(blob + sizeof(BLOBHEADER) + sizeof(DWORD), key_data, AES_KEY_SIZE);

    if (!CryptImportKey(hProv, blob, (DWORD)blob_size, 0, 0, &hKey)) {
        print_last_error("CryptImportKey failed");
        free(blob);
        CryptReleaseContext(hProv, 0);
        return 5;
    }
    free(blob);

    char search_path[MAX_PATH_LEN];
    snprintf(search_path, MAX_PATH_LEN, "%s\\*.logse", input_dir_clean);

    WIN32_FIND_DATAA findData;
    HANDLE hFind = FindFirstFileA(search_path, &findData);
    if (hFind == INVALID_HANDLE_VALUE) {
        fprintf(stderr, "No .logse files found in directory: %s\n", input_dir_clean);
        CryptDestroyKey(hKey);
        CryptReleaseContext(hProv, 0);
        return 6;
    }

    do {
        char name_no_ext[MAX_PATH_LEN];
        size_t flen = strlen(findData.cFileName);
        if (flen <= 6) continue;
        char hexname[256];
        strncpy(hexname, findData.cFileName, flen - 6);
        hexname[flen-6] = '\0';

        hex_to_ascii(hexname, name_no_ext, sizeof(name_no_ext));

        for(char* p = name_no_ext; *p; ++p) {
            if(*p == '/' || *p == '\\') *p = '-';
        }

        char out_path[MAX_PATH_LEN];
        snprintf(out_path, MAX_PATH_LEN, "%s\\%s.log", input_dir_clean, name_no_ext);

        char in_path[MAX_PATH_LEN];
        snprintf(in_path, MAX_PATH_LEN, "%s\\%s", input_dir_clean, findData.cFileName);

        decrypt_file(in_path, out_path, hKey);

    } while (FindNextFileA(hFind, &findData));

    FindClose(hFind);

    CryptDestroyKey(hKey);
    CryptReleaseContext(hProv, 0);

    return 0;
}
