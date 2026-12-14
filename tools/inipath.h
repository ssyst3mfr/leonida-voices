#pragma once
// Outils de test : chemin de LeonidaVoices.ini (variable LV_INI, sinon le dossier courant).
#include <windows.h>
#include <string>
inline std::wstring iniPath() {
    wchar_t b[MAX_PATH] = {};
    if (GetEnvironmentVariableW(L"LV_INI", b, MAX_PATH)) return b;
    GetFullPathNameW(L"LeonidaVoices.ini", MAX_PATH, b, nullptr);
    return b;
}
