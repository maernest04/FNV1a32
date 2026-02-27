#include <stdio.h>
#include <stdint.h>

// FNV-1a 32-bit hash function
uint32_t fnv1a_32(const char *str) {
    uint32_t hash = 2166136261u; // FNV_OFFSET_BASIS
    while (*str) {
        hash ^= (unsigned char)*str;
        hash *= 16777619u;       // FNV_PRIME
        str++;
    }
    return hash;
}

int main() {
    // Array of strings provided by the user
    const char *strings[] = {
        "Pltog",
        "Plstat",
        "Plmode",
        "Pltarg",
        "Plkwlm",
        "Plinit",
        "Pltqcm",
        "Plclmp",
        "lcKp",
        "lcKi",
        "lcKd",
        "lcpid",
        "lcslipRatioTarget",
        "lcToggle",
        "lccurrentSlipRatio",
        "lccurrentVelocityDifference ",
        "lctargetVelocityDifference",
        "lclcTorqueCommand",
        "lcinitialTorque",
        "lck",
        "lcmaxTorque",
        "lcprevTorque",
        "lcuseFilter",
        "lcmode",
        "lcstate",
        "lcphase",
        "effefficiencyToggle",
        "effenergyBudget_kWh",
        "efflapCounter",
        "effcarryOverEnergy_kWh",
        "efftieffInStraights_s",
        "efftieffInCorners_s",
        "effenergySpentInCorners_kWh",
        "effenergySpentInStraights_kWh",
        "efflapEnergySpent_kWh",
        "efftotalLapDistance_km",
        "efffinishedLap",
        "regenregenToggle",
        "regenmode",
        "regenappsTorque",
        "regenbpsTorqueNm",
        "regenregenTorqueCommand",
        "regentorqueLimitDNm",
        "regentorqueAtZeroPedalDNm",
        "regenpercentBPSForMaxRegen",
        "regenpercentAPPSForCoasting",
        "regenpadMu",
        "regentick"
    };

    int num_strings = sizeof(strings) / sizeof(strings[0]);

    printf("%-30s | %-10s | %s\n", "String", "Hash (Hex)", "Hash (Dec)");
    printf("-------------------------------+------------+------------\n");
    
    for (int i = 0; i < num_strings; i++) {
        uint32_t hash = fnv1a_32(strings[i]);
        printf("%-30s | 0x%08X | %u\n", strings[i], hash, hash);
    }

    return 0;
}
