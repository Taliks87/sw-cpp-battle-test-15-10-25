#include "MeleeAttack.hpp"

#include "Damage.hpp"

#include <Core/Targeting/Targeting.hpp>
#include <Features/InteractionKinds.hpp>

namespace sw::features
{
	bool MeleeAttack::tryExecute(core::ActionContext& context)
	{
		auto targets = core::findTargets(
			context.simulation,
			context.self,
			{.kind = interaction_kind::Melee, .minRange = 1, .maxRange = 1});
		if (targets.empty())
		{
			return false;
		}

		core::Entity* target = core::pickRandom(context.simulation.random(), targets);
		applyDamage(context.simulation, context.self, *target, _params.damage);
		return true;
	}
}
