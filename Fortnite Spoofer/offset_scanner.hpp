#pragma once
#include <ntifs.h>
#include <cstdint>
#include <vector>
#include <string>

namespace offset_scanner
{
	struct OffsetInfo
	{
		std::string name;
		uintptr_t offset;
		bool found;
	};
	
	// Dynamic offset scanning using pattern matching
	class OffsetScanner
	{
	public:
		// Scan for offsets in process memory
		bool scan_offsets(HANDLE process_id, PVOID base_address, SIZE_T image_size);
		
		// Get offset by name
		uintptr_t get_offset(const std::string& name);
		
		// Add pattern to scan for
		void add_pattern(const std::string& name, const char* pattern, const char* mask, intptr_t offset_adjust = 0);
		
	private:
		std::vector<OffsetInfo> offsets_;
	};
	
	// Fortnite specific offsets
	namespace fortnite
	{
		extern uintptr_t uworld;
		extern uintptr_t game_instance;
		extern uintptr_t local_players;
		extern uintptr_t player_controller;
		extern uintptr_t player_pawn;
		extern uintptr_t root_component;
		extern uintptr_t player_state;
		extern uintptr_t persistent_level;
		extern uintptr_t actor_array;
		extern uintptr_t actor_count;
		
		// Scan all Fortnite offsets
		bool scan_all_offsets(HANDLE process_id, PVOID base_address);
	}
}

