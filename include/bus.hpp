// Handles memory management and all MBC types
// Also includes utility.h, which is used throughout rest of code
// MMU etc. handles all 

#include "utility.hpp"
#include "ppu.hpp"
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <array>
#include <thread>
#include <filesystem>
#include "apu.hpp"

#ifndef BUS_H
#define BUS_H

class Bus {
public:
	std::vector<uint8_t> cartridge;
	std::array<uint8_t, MAX_EXTERNAL_RAM_SIZE> external_ram = {};
	std::array<uint8_t, MAX_WRAM_SIZE> wram = {};
	std::array<uint8_t, HRAM_SIZE> hram = {};

	uint8_t IE = 0; // IE register
	uint16_t t_cycle = 0;

	std::string rom_name;

	uint8_t val_ly = 0;

	uint8_t old_joypad_byte = 0xFF;

	PPU ppu = PPU();
	APU apu = APU();


	// MBC Registers and Info

	uint8_t cartridge_type;
	int mbc;

	int rom_size_kb;
	int num_rom_banks;

	int ram_size_kb;
	int num_ram_banks;

	bool battery_enabled = false;
	bool ram_enable;
	bool allow_save = true;
	uint16_t rom_bank_number;
	uint16_t ram_bank_number;
	uint16_t rtc_reg_number;
	uint8_t banking_mode;


	uint8_t rtc_seconds;
	uint8_t rtc_minutes;
	uint8_t rtc_hours;
	uint8_t rtc_day_l;
	uint8_t rtc_day_h;

	uint8_t rom_address_bytes;
	uint8_t ram_address_bytes;

	// End of MBC Registers and Info

	bool rtc_reg_mapped = true;
	bool finished_boot = false;
	bool tima_overflow = false;
	bool serial_interrupt_request = false;
	bool reset_tima = false;
	bool update_frame = false;
	bool dma_transfer = false;
	bool double_speed = false;

	int dma_delay = 0;
	int dma_iter = 0;

	uint8_t cycles_since_serial = 0;
	uint8_t prev_sc7 = 0;

	bool up, down, left, right;
	bool a, b, start, select;
	uint16_t dma_start = 0;

	uint16_t gpdma_exec_pause = 0;

	bool hdma_active = false;
	uint16_t hdma_src = 0;
	uint16_t hdma_dest = 0;
	uint16_t hdma_blocks_remaining = 0;

	int hardware_mode = DMG_MODE;

	Bus();

	void update_timers(bool writing_tma = false, uint8_t old_tma = 0);

	void set_hardware_mode(int mode);

	void request_interrupt(uint8_t interrupt);
	void reset_if(uint8_t interrupt);

	void load_save(std::string& username);
	void create_save(std::string& username);

	void set_joypad(bool up, bool down, bool left, bool right, bool a, bool b, bool start, bool select);

	void t_tick(bool writing_tma = false, uint8_t old_tma = 0);
	void m_tick(bool writing_tma = false, uint8_t old_tma = 0);
	void load_rom(std::string& rom_directory);
	void print_cartridge();

	void gpdma(uint8_t value);
	void hdma(uint8_t value);
	void hdma_do_block();
	void vram_dma(uint8_t value);

	bool is_bootrom(uint16_t address);
	uint8_t get_bootrom(uint16_t address);

	void mbc_set(uint16_t address, uint8_t value);
	void set(uint16_t address, uint8_t value, bool tick = true, bool timer_update = false);
	void set_wram(uint16_t address, uint8_t value);
	uint8_t mbc_fetch(uint16_t address);
	uint8_t fetch_wram(uint16_t address);
	uint8_t fetch(uint16_t address, bool tick = true);

	std::array<uint8_t, 256> bootrom_gb;
	std::array<uint8_t, 2304> bootrom_gbc;
};

#endif