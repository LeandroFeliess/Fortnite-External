#include "offset_scanner.hpp"
#include "advanced_memory.hpp"
#include "pattern.hpp"
#include <ntifs.h>

namespace offset_scanner
{
	bool OffsetScanner::scan_offsets(HANDLE process_id, PVOID base_address, SIZE_T image_size)
	{
		if (!base_address || !image_size)
			return false;

		for (auto& offset_info : offsets_)
		{
			// Find pattern in memory
			PVOID found = advanced_memory::scan_pattern(base_address, image_size, 
				offset_info.pattern.c_str(), offset_info.mask.c_str());
			
			if (found)
			{
				offset_info.offset = reinterpret_cast<uintptr_t>(found) + offset_info.adjust;
				offset_info.found = true;
			}
		}

		return true;
	}

	uintptr_t OffsetScanner::get_offset(const std::string& name)
	{
		for (const auto& offset_info : offsets_)
		{
			if (offset_info.name == name && offset_info.found)
				return offset_info.offset;
		}
		return 0;
	}

	void OffsetScanner::add_pattern(const std::string& name, const char* pattern, const char* mask, intptr_t offset_adjust)
	{
		OffsetInfo info;
		info.name = name;
		info.pattern = pattern;
		info.mask = mask;
		info.adjust = offset_adjust;
		info.found = false;
		offsets_.push_back(info);
	}

	// Fortnite specific offsets
	namespace fortnite
	{
		uintptr_t uworld = 0;
		uintptr_t game_instance = 0;
		uintptr_t local_players = 0;
		uintptr_t player_controller = 0;
		uintptr_t player_pawn = 0;
		uintptr_t root_component = 0;
		uintptr_t player_state = 0;
		uintptr_t persistent_level = 0;
		uintptr_t actor_array = 0;
		uintptr_t actor_count = 0;

		bool scan_all_offsets(HANDLE process_id, PVOID base_address)
		{
			OffsetScanner scanner;
			
			// Add patterns for Fortnite offsets
			// These patterns need to be updated per game version
			scanner.add_pattern("UWorld", "\x48\x8B\x05\x00\x00\x00\x00\x4C\x8B\xF2", "xxx????xxx", 7);
			scanner.add_pattern("GameInstance", "\x48\x8B\x0D\x00\x00\x00\x00\xE8\x00\x00\x00\x00\x48\x8B\xC8", "xxx????x????xxx", 7);
			// Add more patterns as needed
			
			// Get image size
			NTSTATUS status;
			MEMORY_BASIC_INFORMATION mbi;
			if (ZwQueryVirtualMemory(process_id, base_address, MemoryBasicInformation, &mbi, sizeof(mbi), nullptr) != STATUS_SUCCESS)
				return false;

			return scanner.scan_offsets(process_id, base_address, mbi.RegionSize);
		}
	}
}

