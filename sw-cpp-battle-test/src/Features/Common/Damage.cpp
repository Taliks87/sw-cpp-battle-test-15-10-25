#include "Damage.hpp"

#include <Core/Components/Health.hpp>
#include <IO/Events/UnitAttacked.hpp>

namespace sw::features
{
	void applyDamage(core::Simulation& simulation, const core::Entity& attacker, core::Entity& target, uint32_t damage)
	{
		auto& health = target.get<core::Health>();
		health.hp = damage >= health.hp ? 0u : health.hp - damage;
		simulation.events().emit(io::UnitAttacked{attacker.id(), target.id(), damage, health.hp});
	}
}
