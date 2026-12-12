#include "GridMap.hpp"

#include <stdexcept>
#include <string>

namespace sw::core
{
	GridMap::GridMap(uint32_t width, uint32_t height) :
			_width(width),
			_height(height),
			_cells(static_cast<size_t>(width) * height)
	{
		if (width == 0 || height == 0)
		{
			throw std::runtime_error("Map size must be positive");
		}
	}

	bool GridMap::contains(Cell cell) const
	{
		return cell.x < _width && cell.y < _height;
	}

	bool GridMap::isFree(Cell cell) const
	{
		return contains(cell) && !_cells[indexOf(cell)].has_value();
	}

	std::optional<EntityId> GridMap::occupant(Cell cell) const
	{
		return contains(cell) ? _cells[indexOf(cell)] : std::nullopt;
	}

	void GridMap::occupy(Cell cell, EntityId id)
	{
		if (!isFree(cell))
		{
			throw std::runtime_error(
				"Cell " + std::to_string(cell.x) + "," + std::to_string(cell.y) + " is outside the map or occupied");
		}
		_cells[indexOf(cell)] = id;
	}

	void GridMap::release(Cell cell)
	{
		if (contains(cell))
		{
			_cells[indexOf(cell)].reset();
		}
	}

	size_t GridMap::indexOf(Cell cell) const
	{
		return static_cast<size_t>(cell.y) * _width + static_cast<size_t>(cell.x);
	}
}
