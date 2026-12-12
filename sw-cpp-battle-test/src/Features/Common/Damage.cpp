#include "Damage.hpp"

#include <Core/Components/Health.hpp>
#include <IO/Events/UnitAttacked.hpp>

#include <algorithm>

namespace sw::features
{
	void applyDamage(core::Simulation& simulation, const core::Entity& attacker, core::Entity& target, uint32_t damage)
	{
		auto& health = target.get<core::Health>();
		health.hp -= static_cast<int32_t>(damage);
		const uint32_t targetHp = static_cast<uint32_t>(std::max(health.hp, 0));
		simulation.events().emit(io::UnitAttacked{attacker.id(), target.id(), damage, targetHp});
	}
}
