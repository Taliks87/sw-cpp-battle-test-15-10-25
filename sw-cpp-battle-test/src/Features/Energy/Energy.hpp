#pragma once

#include <Core/Entity.hpp>
#include <Features/ActionIds.hpp>

#include <cstdint>
#include <string>
#include <unordered_map>
#include <utility>

namespace sw::features
{
	struct Energy
	{
		uint32_t current{};
		uint32_t max{};
		uint32_t regenPerTurn{};
	};

	/// @brief Energy price of actions by IAction::id(); unlisted actions are free
	struct EnergyCosts
	{
		std::unordered_map<std::string, uint32_t> byAction;

		uint32_t costOf(ActionId actionId) const
		{
			const auto it = byAction.find(std::string{actionId});
			return it == byAction.end() ? 0 : it->second;
		}
	};

	/// @brief Makes the unit's actions consume energy; has effect only while EnergyModule is enabled
	inline void withEnergy(core::Entity& unit, Energy energy, EnergyCosts costs)
	{
		unit.add<Energy>(energy);
		unit.add<EnergyCosts>(std::move(costs));
	}
}
