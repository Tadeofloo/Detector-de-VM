// ArtifactsDetect.cpp

#include "ArtifactsDetect.h"
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>

#if defined(_WIN32) || defined(_WIN64)
#include <windows.h>
#include <tlhelp32.h> 
#endif

const std::vector<std::string> VM_MAC_OUIs = {
    "08:00:27", "00:05:69", "00:0C:29", "00:50:56", "00:03:FF", "52:54:00",
};

// Función auxiliar (Solo necesaria en Windows)
#if defined(_WIN32) || defined(_WIN64)
const char* VM_PROCESSES[] = { "VBoxService.exe", "vmtoolsd.exe", "VBoxTray.exe" };

bool procesoExiste(const char* nombre) {
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    PROCESSENTRY32 pe{};
    pe.dwSize = sizeof(pe);
    if (!Process32First(snap, &pe)) { CloseHandle(snap); return false; }

    do {
        if (_stricmp(pe.szExeFile, nombre) == 0) {
            CloseHandle(snap); return true;
        }
    } while (Process32Next(snap, &pe));

    CloseHandle(snap); return false;
}
#endif

// --- Implementación para Windows ---
#if defined(_WIN32) || defined(_WIN64)
bool detect_artifacts_windows() {
    for (const char* vm_process : VM_PROCESSES) {
        if (procesoExiste(vm_process)) { return true; }
    }
    return false;
}
// --- Linux Stub ---
bool detect_artifacts_linux() { return false; }

// --- Implementación para Linux (MAC OUI) ---
#elif defined(__linux__)

std::string get_mac_address(const std::string& interface_name) {
    std::ifstream file("/sys/class/net/" + interface_name + "/address");
    std::string mac_address;
    if (file.is_open()) { std::getline(file, mac_address); }
    return mac_address;
}

bool detect_artifacts_linux() {
    const std::vector<std::string> interfaces = {"eth0", "wlan0", "enp0s3", "ens33", "enp0s25"};
    
    for (const auto& interface : interfaces) {
        std::string mac = get_mac_address(interface);
        if (mac.length() >= 8) {
            std::string oui = mac.substr(0, 8); 
            for (const auto& vm_oui : VM_MAC_OUIs) {
                if (oui == vm_oui) { return true; }
            }
        }
    }
    return false;
}
// --- Windows Stub ---
bool detect_artifacts_windows() { return false; }
#endif