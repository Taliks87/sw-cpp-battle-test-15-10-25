#pragma once

#include <Core/Types.hpp>

namespace sw::features
{
	/// @brief Destination of a MARCH order, removed once the unit reaches it
	struct MarchTarget
	{
		core::Cell cell;
	};
}
