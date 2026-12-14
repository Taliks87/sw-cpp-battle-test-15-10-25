#pragma once

#include <Core/Entity.hpp>

#include <cstdint>

namespace sw::core
{
	/// @brief Entities with HP == 0 finish the current turn and are removed before the next one
	struct Health
	{
		uint32_t hp{};
	};

	/// @brief Entities without Health are alive until they are explicitly removed
	inline bool isAlive(const Entity& entity)
	{
		if (entity.isRemovalScheduled())
		{
			return false;
		}
		const auto* health = entity.tryGet<Health>();
		return health == nullptr || health->hp > 0;
	}
}
