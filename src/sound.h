#pragma once

#include <stdio.h>
#include <stdlib.h>

#include <windows.h>
#include <mmsystem.h>

inline BOOL PlayFromMemory(void* data, size_t size) {
    if (!data || size == 0) return FALSE;
    return PlaySoundA((LPCSTR)data, NULL, SND_MEMORY | SND_ASYNC | SND_NODEFAULT);
}