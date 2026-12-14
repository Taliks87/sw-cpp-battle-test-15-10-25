#include "RangedAttack.hpp"

#include "Damage.hpp"

#include <Core/Targeting/Targeting.hpp>
#include <Features/InteractionKinds.hpp>

namespace sw::features
{
	bool RangedAttack::tryExecute(core::ActionContext& context)
	{
		if (_params.blockedByAdjacentUnits && core::hasUnitsNearby(context.simulation, context.self, 1))
		{
			return false;
		}

		auto targets = core::findTargets(
			context.simulation,
			context.self,
			{.kind = interaction_kind::Ranged,
			 .minRange = _params.minRange,
			 .maxRange = _params.maxRange});
		if (targets.empty())
		{
			return false;
		}

		core::Entity* target = core::pickRandom(context.simulation.random(), targets);
		applyDamage(context.simulation, context.self, *target, _params.damage);
		return true;
	}
}
