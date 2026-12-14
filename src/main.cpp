#include <iostream>
#include <sstream>
#include <sys/stat.h>
#include <vector>
#include <limits>
#include <string>
#include <filesystem>
#include "gb.hpp"

int get_valid_number(const std::string& prompt) {
	std::string input;
	int number;

	while (true) {
		std::cout << prompt << "\n>>";
		std::getline(std::cin, input);

		std::stringstream ss(input);
		char extra;

		if (ss >> number && !(ss >> extra)) {
			return number;
		}

		std::cout << "Invalid input. Please enter a number.\n";
	}
}

int main(int argc, char *argv[]) {

	std::string game;
	GB gameboy;
	struct stat sb;

	bool running = true;
	while(running) {
		bool load_save = false;
		std::string chosen_save = "";

		int hardware_mode = get_valid_number("Enter hardware mode (0 = Game Boy, 1 = Game Boy Color)");

		while (hardware_mode != DMG_MODE && hardware_mode != CGB_MODE) {
		    std::cout << "Invalid hardware mode. Enter 0 or 1.\n";
		    hardware_mode = get_valid_number(
		        "Enter hardware mode (0 = Game Boy, 1 = Game Boy Color)"
		    );
		}

		std::cout << "Enter a game name\n>> ";
		std::cin >> game;
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		
		if (game == "exit") {
			running = false;
			continue;
		}

		std::string directory = "rom/" + game + ".gb" + ( (hardware_mode == CGB_MODE) ? "c" : "");
		std::string saves = "saves/" + game + ( (hardware_mode == CGB_MODE) ? "_gbc" : "_gb");
		if (stat(saves.c_str(), &sb) == 0) {
			std::cout << "Saves for this game exist...\n";
			int i = 0;
			std::vector<std::string> save_files;
			for (const auto& e : std::filesystem::directory_iterator(saves)) {
				i++;
				std::string save_file = e.path().stem().string();
				save_files.push_back(save_file);
				std::cout << i << ". " << save_file << "\n";
			}
			i = get_valid_number("Enter number to load save data (0 to create a new save)");

			while (i < 0 || i > save_files.size()) {
			    std::cout << "Invalid selection. Please try again.\n";
			    i = get_valid_number("Enter number to load save data (0 to create a new save)");
			}
			if (i != 0) {
				load_save = true;
				chosen_save = save_files[i - 1];
			}
		}
		if (stat(directory.c_str(), &sb) == 0) {
			gameboy.cpu.bus.rom_name = game + ( (hardware_mode == CGB_MODE) ? "_gbc" : "_gb");
			gameboy.set_hardware_mode(hardware_mode);
			gameboy.run_rom(directory, load_save, chosen_save);
			running = false;
		} else {
			if (game == "exit") {
				running = false;
			} else {
				std::cout << "That game ROM does not exist\n";
			}
		}
	}
	return 0;
}