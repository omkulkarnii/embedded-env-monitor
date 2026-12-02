CC      = gcc
CFLAGS  = -Wall -Wextra -std=c99 -O2
SRC     = $(wildcard src/*.c)
TARGET  = env_monitor

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC)

clean:
	rm -f $(TARGET) $(TARGET).exe eeprom_sim.bin

.PHONY: all clean
