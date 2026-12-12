#pragma once

#include <Core/Simulation.hpp>

#include <cstdint>

namespace sw::features
{
	/// @brief Subtracts damage from target HP and logs UNIT_ATTACKED.
	/// Internal HP may go below zero; the event reports targetHp as max(hp, 0).
	void applyDamage(core::Simulation& simulation, const core::Entity& attacker, core::Entity& target, uint32_t damage);
}
