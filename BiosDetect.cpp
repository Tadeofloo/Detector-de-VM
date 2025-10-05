// BiosDetect.cpp

#include "BiosDetect.h"
#include <iostream>
#include <fstream>
#include <string>

#if defined(_WIN32) || defined(_WIN64)
#include <windows.h>
#endif

const std::string VM_ARTIFACTS[] = {
    "VBOX", "VMWARE", "QEMU", "MICROSOFT"
};

// --- Implementación para Windows ---
#if defined(_WIN32) || defined(_WIN64)

bool detect_bios_windows() {
    const char* vm_registry_keys[] = {
        "SOFTWARE\\VMware, Inc.\\VMware Tools",
        "HARDWARE\\ACPI\\DSDT\\VBOX_" 
    };

    for (const char* key : vm_registry_keys) {
        HKEY hKey;
        if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, key, 0, KEY_READ, &hKey) == ERROR_SUCCESS) {
            RegCloseKey(hKey);
            return true; 
        }
    }
    
    char buffer[256];
    DWORD bufferSize = sizeof(buffer);
    if (RegGetValueA(HKEY_LOCAL_MACHINE, 
                     "HARDWARE\\DESCRIPTION\\System", 
                     "SystemBiosVersion", 
                     RRF_RT_REG_SZ, 
                     NULL, 
                     buffer, 
                     &bufferSize) == ERROR_SUCCESS) {
        
        std::string bios_version(buffer);
        if (bios_version.find("VBOX") != std::string::npos || 
            bios_version.find("VMWARE") != std::string::npos) {
            return true;
        }
    }

    return false;
}
// --- Stub para Linux ---
bool detect_bios_linux() { return false; }

// --- Implementación para Linux ---
#elif defined(__linux__)

std::string read_dmi_file(const std::string& filename) {
    std::ifstream file("/sys/class/dmi/id/" + filename);
    std::string content;
    if (file.is_open()) {
        std::getline(file, content);
    }
    return content;
}

bool detect_bios_linux() {
    const std::string dmi_files[] = {
        "sys_vendor", "product_name", "bios_vendor"
    };

    for (const auto& file : dmi_files) {
        std::string content = read_dmi_file(file);
        for (const auto& artifact : VM_ARTIFACTS) {
            if (content.find(artifact) != std::string::npos || 
                content.find("VirtualBox") != std::string::npos || 
                content.find("VMware") != std::string::npos) {
                return true; 
            }
        }
    }
    return false;
}
// --- Stub para Windows ---
bool detect_bios_windows() { return false; }

#endif