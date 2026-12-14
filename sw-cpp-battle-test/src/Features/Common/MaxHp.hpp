#pragma once

#include <Core/Components/Health.hpp>
#include <Core/Entity.hpp>
#include <cstdint>

namespace sw::features
{
	/// @brief HP the unit had when it was created. Healing never goes above this
	struct MaxHp
	{
		uint32_t value{};
	};

	inline void giveHealth(core::Entity& unit, uint32_t hp)
	{
		unit.add<core::Health>(hp);
		unit.add<MaxHp>(hp);
	}

	/// @brief HP the unit can still receive. Zero when MaxHp is missing or the unit is already full
	inline uint32_t missingHp(const core::Entity& unit)
	{
		const auto* health = unit.tryGet<core::Health>();
		const auto* maxHp = unit.tryGet<MaxHp>();
		if (health == nullptr || maxHp == nullptr || health->hp >= maxHp->value)
		{
			return 0;
		}
		return maxHp->value - health->hp;
	}
}
