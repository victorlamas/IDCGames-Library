#pragma once
#include <Windows.h>
#include <cwchar>
#include <cstdio>

namespace idc_compat {
    inline bool CopyClientKey(const wchar_t* secret, char (&output)[65]) {
        if (!secret) return false;
        const size_t length = wcsnlen_s(secret, 65);
        if (length == 0 || length > 64) return false;
        for (size_t index = 0; index < length; ++index) {
            const wchar_t character = secret[index];
            if (character < 33 || character > 126 || character == L'"' || character == L'\\') return false;
            output[index] = static_cast<char>(character);
        }
        output[length] = '\0';
        return true;
    }

    inline bool BuildInitData(char (&output)[128], const char (&secret)[65], unsigned long processId) {
        return sprintf_s(output, sizeof(output), "{\"gameSecret\":\"%s\", \"processID\":%lu }", secret, processId) > 0;
    }
}
