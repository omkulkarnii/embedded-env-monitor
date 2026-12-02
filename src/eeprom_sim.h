#ifndef EEPROM_SIM_H
#define EEPROM_SIM_H

typedef struct {
    float temp_warning_threshold;
    float temp_critical_threshold;
    int   total_boot_count;
} Config;

/* Loads config from persistent storage (a file, standing in for
 * EEPROM/Flash on a real MCU). If none exists yet, sensible
 * defaults are returned -- like first-boot behaviour on real
 * hardware with blank EEPROM. */
void EEPROM_Load(Config *cfg);
void EEPROM_Save(const Config *cfg);

#endif /* EEPROM_SIM_H */
