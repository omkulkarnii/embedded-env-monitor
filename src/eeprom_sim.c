#include "eeprom_sim.h"
#include <stdio.h>

#define EEPROM_FILE "eeprom_sim.bin"

void EEPROM_Load(Config *cfg) {
    FILE *f = fopen(EEPROM_FILE, "rb");
    if (f && fread(cfg, sizeof(Config), 1, f) == 1) {
        fclose(f);
        cfg->total_boot_count += 1;
        printf("[EEPROM] Config loaded. Boot count = %d\n", cfg->total_boot_count);
    } else {
        if (f) fclose(f);
        /* "Blank EEPROM" -> defaults, same as first power-on of a new board */
        cfg->temp_warning_threshold  = 32.0f;
        cfg->temp_critical_threshold = 38.0f;
        cfg->total_boot_count = 1;
        printf("[EEPROM] No saved config found, using defaults (first boot)\n");
    }
}

void EEPROM_Save(const Config *cfg) {
    FILE *f = fopen(EEPROM_FILE, "wb");
    if (f) {
        fwrite(cfg, sizeof(Config), 1, f);
        fclose(f);
        printf("[EEPROM] Config saved (boot_count=%d)\n", cfg->total_boot_count);
    } else {
        printf("[EEPROM] ERROR: could not save config!\n");
    }
}
