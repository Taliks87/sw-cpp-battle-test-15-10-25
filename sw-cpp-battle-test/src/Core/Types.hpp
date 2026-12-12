#pragma once

#include <algorithm>
#include <cstdint>

namespace sw::core
{
	using EntityId = uint32_t;

	struct Cell
	{
		uint32_t x{};
		uint32_t y{};

		friend bool operator==(const Cell&, const Cell&) = default;
	};

	/// @brief Distance in turns of 8-directional movement (Chebyshev distance)
	constexpr uint32_t distance(Cell a, Cell b)
	{
		const uint32_t dx = a.x > b.x ? a.x - b.x : b.x - a.x;
		const uint32_t dy = a.y > b.y ? a.y - b.y : b.y - a.y;
		return std::max(dx, dy);
	}
}
