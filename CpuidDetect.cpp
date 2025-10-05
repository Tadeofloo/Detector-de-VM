// CpuidDetect.cpp

#include "CpuidDetect.h"
#include <iostream>

#if defined(_WIN32) || defined(_WIN64)
#include <intrin.h> 

// --- Implementación para Windows ---
bool detect_cpuid_windows() {
    int cpu_info[4];
    const int ECX_INDEX = 2;
    __cpuid(cpu_info, 1);
    return (cpu_info[ECX_INDEX] >> 31) & 1;
}

// --- Stub para Linux ---
bool detect_cpuid_linux() { return false; }

#elif defined(__linux__)
#include <cpuid.h> 

// --- Implementación para Linux ---
bool detect_cpuid_linux() {
    unsigned int eax, ebx, ecx, edx;
    if (__get_cpuid(1, &eax, &ebx, &ecx, &edx)) {
        return (ecx >> 31) & 1;
    }
    return false;
}

// --- Stub para Windows ---
bool detect_cpuid_windows() { return false; }

#endif