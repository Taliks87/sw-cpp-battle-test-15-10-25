#pragma once

#include "ITargetRule.hpp"

#include <cstdint>
#include <string_view>
#include <vector>

namespace sw::core
{
	class Simulation;

	struct TargetQuery
	{
		std::string_view kind{};
		uint32_t minRange{1};
		uint32_t maxRange{1};
	};

	/// @brief Alive entities with Position and Health that pass all registered target rules
	[[nodiscard]] std::vector<Entity*> findTargets(Simulation& simulation, const Entity& source, const TargetQuery& query);

	/// @brief Whether any other alive unit (entity with Health) is within the radius
	[[nodiscard]] bool hasUnitsNearby(Simulation& simulation, const Entity& source, uint32_t radius);
}
