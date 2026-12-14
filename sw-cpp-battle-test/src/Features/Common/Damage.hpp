#pragma once

#include <Core/Simulation.hpp>

#include <cstdint>

namespace sw::features
{
	/// @brief Subtracts damage from target HP (clamped at 0) and logs UNIT_ATTACKED.
	void applyDamage(core::Simulation& simulation, const core::Entity& attacker, core::Entity& target, uint32_t damage);
}
