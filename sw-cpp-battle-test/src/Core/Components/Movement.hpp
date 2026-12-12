#pragma once

#include <cstdint>

namespace sw::core
{
	/// @brief Entities without Movement are static and never change their position
	struct Movement
	{
		uint32_t stepsPerTurn{1};
	};
}
