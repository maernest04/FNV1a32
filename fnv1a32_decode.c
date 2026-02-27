#include <stdio.h>
#include <stdint.h>
#include <string.h>

// Pre-computed lookup table structure
typedef struct {
    uint32_t hash;
    const char* string;
} HashEntry;

// The FNV-1a 32-bit hash function
uint32_t fnv1a_32(const char *str) {
    uint32_t hash = 2166136261u;
    while (*str) {
        hash ^= (unsigned char)*str;
        hash *= 16777619u;
        str++;
    }
    return hash;
}

// Function to "decode" by looking up the hash in our dictionary
const char* decode_hash(uint32_t target_hash, HashEntry table[], int table_size) {
    for (int i = 0; i < table_size; i++) {
        if (table[i].hash == target_hash) {
            return table[i].string; // Found a match!
        }
    }
    return "UNKNOWN_HASH (Not in dictionary)"; // Not in our dictionary
}

int main() {
    // Array of strings provided by the user
    const char *strings[] = {
        "Pltog", "Plstat", "Plmode", "Pltarg", "Plkwlm",
        "Plinit", "Pltqcm", "Plclmp", "lcKp", "lcKi",
        "lcKd", "lcpid", "lcslipRatioTarget", "lcToggle",
        "lccurrentSlipRatio", "lccurrentVelocityDifference ",
        "lctargetVelocityDifference", "lclcTorqueCommand",
        "lcinitialTorque", "lck", "lcmaxTorque", "lcprevTorque",
        "lcuseFilter", "lcmode", "lcstate", "lcphase",
        "effefficiencyToggle", "effenergyBudget_kWh", "efflapCounter",
        "effcarryOverEnergy_kWh", "efftieffInStraights_s",
        "efftieffInCorners_s", "effenergySpentInCorners_kWh",
        "effenergySpentInStraights_kWh", "efflapEnergySpent_kWh",
        "efftotalLapDistance_km", "efffinishedLap", "regenregenToggle",
        "regenmode", "regenappsTorque", "regenbpsTorqueNm",
        "regenregenTorqueCommand", "regentorqueLimitDNm",
        "regentorqueAtZeroPedalDNm", "regenpercentBPSForMaxRegen",
        "regenpercentAPPSForCoasting", "regenpadMu", "regentick"
    };
    int num_strings = sizeof(strings) / sizeof(strings[0]);

    // 1. Build the lookup table (Dictionary) in memory
    HashEntry lookup_table[num_strings];
    for (int i = 0; i < num_strings; i++) {
        lookup_table[i].hash = fnv1a_32(strings[i]);
        lookup_table[i].string = strings[i];
    }

    // 2. Simulate receiving raw hash values (e.g., over CAN bus)
    uint32_t received_hash1 = 0xDE44A6DD; // We know this is "Pltog"
    uint32_t received_hash2 = 0xD20146E5; // We know this is "regenpadMu"
    uint32_t received_hash3 = 0x12345678; // A random hash we've never seen

    printf("--- HASH DECODING SIMULATION ---\n\n");

    // 3. Attempt to "decode" them
    printf("Received Hash: 0x%08X\n", received_hash1);
    printf("Decoded String: %s\n\n", decode_hash(received_hash1, lookup_table, num_strings));

    printf("Received Hash: 0x%08X\n", received_hash2);
    printf("Decoded String: %s\n\n", decode_hash(received_hash2, lookup_table, num_strings));

    printf("Received Hash: 0x%08X\n", received_hash3);
    printf("Decoded String: %s\n\n", decode_hash(received_hash3, lookup_table, num_strings));

    return 0;
}
