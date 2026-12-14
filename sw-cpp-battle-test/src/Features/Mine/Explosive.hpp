#pragma once

#include <cstdint>

namespace sw::features
{
	/// @brief Mine payload. `armed` means it detonates at the start of the next turn
	struct Explosive
	{
		static constexpr uint32_t TriggerRadius = 2;
		static constexpr uint32_t BlastRadius = 3;

		uint32_t power{};
		bool armed{false};
	};
}
