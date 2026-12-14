#pragma once

#include "Types.hpp"

#include <optional>
#include <vector>

namespace sw::core
{
	/// @brief Map bounds and occupancy of cells by entities that block them
	class GridMap
	{
	private:
		uint32_t _width;
		uint32_t _height;
		std::vector<std::optional<EntityId>> _cells;

	public:
		GridMap(uint32_t width, uint32_t height);

		uint32_t width() const
		{
			return _width;
		}

		uint32_t height() const
		{
			return _height;
		}

		bool contains(Cell cell) const;
		bool isFree(Cell cell) const;
		std::optional<EntityId> occupant(Cell cell) const;

		/// @throws std::runtime_error if the cell is outside the map or already occupied
		void occupy(Cell cell, EntityId id);
		void release(Cell cell);

	private:
		size_t indexOf(Cell cell) const;
	};
}
