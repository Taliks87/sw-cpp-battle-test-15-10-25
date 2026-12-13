#include "Targeting.hpp"

#include <Core/Components/Health.hpp>
#include <Core/Components/Position.hpp>
#include <Core/Simulation.hpp>
#include <algorithm>


namespace sw::core
{
	namespace
	{
		bool isUnitCandidate(const Entity& source, const Entity& candidate)
		{
			return &candidate != &source && isAlive(candidate) && candidate.has<Position>() && candidate.has<Health>();
		}

		bool inShiftedRange(uint32_t distance, const TargetQuery& query, int32_t shift)
		{
			const int64_t minRange = std::max<int64_t>(0, static_cast<int64_t>(query.minRange) + shift);
			const int64_t maxRange = static_cast<int64_t>(query.maxRange) + shift;
			return distance >= minRange && distance <= maxRange;
		}
	}

	std::vector<Entity*> findTargets(Simulation& simulation, const Entity& source, const TargetQuery& query)
	{
		std::vector<Entity*> targets;
		const auto* sourcePosition = source.tryGet<Position>();
		if (sourcePosition == nullptr)
		{
			return targets;
		}

		for (const auto& candidate : simulation.world().entities())
		{
			if (!isUnitCandidate(source, *candidate))
			{
				continue;
			}

			const Interaction interaction{source, *candidate, query.kind};
			int32_t shift = 0;
			bool allowed = true;
			for (const auto& rule : simulation.targetRules())
			{
				if (!rule->allows(interaction))
				{
					allowed = false;
					break;
				}
				shift += rule->rangeShift(interaction);
			}

			if (!allowed)
			{
				continue;
			}

			const uint32_t range = distance(sourcePosition->cell, candidate->get<Position>().cell);
			if (inShiftedRange(range, query, shift))
			{
				targets.push_back(candidate.get());
			}
		}
		return targets;
	}

	bool hasUnitsNearby(Simulation& simulation, const Entity& source, uint32_t radius)
	{
		const auto* sourcePosition = source.tryGet<Position>();
		if (sourcePosition == nullptr)
		{
			return false;
		}

		const auto& entities = simulation.world().entities();
		return std::any_of(
			entities.begin(),
			entities.end(),
			[&](const auto& candidate)
			{
				return isUnitCandidate(source, *candidate)
					   && distance(sourcePosition->cell, candidate->template get<Position>().cell) <= radius;
			});
	}
}
