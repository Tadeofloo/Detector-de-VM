// main.cpp

#include <iostream>
#include <iomanip>
#include <string>

#include "CpuidDetect.h"
#include "BiosDetect.h" 
#include "ArtifactsDetect.h" 

// Función auxiliar: Muestra el resultado
void print_test_result(const std::string& technique_name, bool native_detected, bool opposite_detected) {
    const int TECH_WIDTH = 30;
    const int RESULT_WIDTH = 20;

    std::cout << std::left << std::setw(TECH_WIDTH) << technique_name;

    auto format_result = [](bool detected) {
        return detected ? "Detecta (VM)" : "No Detecta (Host)";
    };
    
    // Orden fijo de impresión: Linux, luego Windows
#if defined(__linux__)
    std::cout << std::left << std::setw(RESULT_WIDTH) << format_result(native_detected);
    std::cout << std::left << std::setw(RESULT_WIDTH) << format_result(opposite_detected) << std::endl;
#elif defined(_WIN32) || defined(_WIN64)
    std::cout << std::left << std::setw(RESULT_WIDTH) << format_result(opposite_detected);
    std::cout << std::left << std::setw(RESULT_WIDTH) << format_result(native_detected) << std::endl;
#endif
}


// Función Principal
int main() {
    
#if defined(__linux__)
    std::cout << "--- Detector de Entornos Virtuales [LINUX Nativo] ---" << std::endl;
#elif defined(_WIN32) || defined(_WIN64)
    std::cout << "--- Detector de Entornos Virtuales [WINDOWS Nativo] ---" << std::endl;
#else
    std::cout << "--- Detector de Entornos Virtuales [Plataforma No Soportada] ---" << std::endl;
    return 1;
#endif

    std::cout << "Ejecutando 3 tecnicas anti-VM..." << std::endl;
    std::cout << std::endl;
    
    std::cout << std::left << std::setw(30) << "Técnica";
    std::cout << std::left << std::setw(20) << "Linux (Host/VM)";
    std::cout << std::left << std::setw(20) << "Windows (Host/VM)" << std::endl;
    std::cout << std::string(70, '-') << std::endl;

    // --- Ejecución y Reporte ---

#if defined(__linux__)
    print_test_result("CPUID Hypervisor Bit", detect_cpuid_linux(), detect_cpuid_windows());
    print_test_result("BIOS/DMI Artifacts", detect_bios_linux(), detect_bios_windows());
    print_test_result("Artifacts (MAC OUI)", detect_artifacts_linux(), detect_artifacts_windows());
    
#elif defined(_WIN32) || defined(_WIN64)
    print_test_result("CPUID Hypervisor Bit", detect_cpuid_windows(), detect_cpuid_linux());
    print_test_result("BIOS/DMI Artifacts", detect_bios_windows(), detect_bios_linux());
    print_test_result("Artifacts (Processes)", detect_artifacts_windows(), detect_artifacts_linux());
#endif

    std::cout << std::string(70, '-') << std::endl;
    std::cout << "Pruebas completadas. Registre el resultado en su README.md." << std::endl;

    return 0;
} 