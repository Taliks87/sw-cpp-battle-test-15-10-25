#include "Heal.hpp"

#include "MaxHp.hpp"

#include <Core/Components/Health.hpp>
#include <Core/Random.hpp>
#include <Core/Simulation.hpp>
#include <Core/Targeting/Targeting.hpp>
#include <Features/InteractionKinds.hpp>
#include <IO/Events/UnitHealed.hpp>
#include <algorithm>
#include <vector>

namespace sw::features
{
	bool Heal::tryExecute(core::ActionContext& context)
	{
		if (_params.amount == 0)
		{
			return false;
		}

		auto targets = core::findTargets(
			context.simulation,
			context.self,
			{.kind = interaction_kind::Support, .minRange = 0, .maxRange = _params.radius});

		std::vector<core::Entity*> wounded;
		wounded.reserve(targets.size());
		for (core::Entity* target : targets)
		{
			if (missingHp(*target) > 0)
			{
				wounded.push_back(target);
			}
		}
		if (wounded.empty())
		{
			return false;
		}

		core::Entity& target = *core::pickRandom(context.simulation.random(), wounded);
		const uint32_t healed = std::min(_params.amount, missingHp(target));
		if (healed == 0)
		{
			return false;
		}

		auto& health = target.get<core::Health>();
		health.hp += healed;
		context.simulation.events().emit(io::UnitHealed{context.self.id(), target.id(), healed, health.hp});
		return true;
	}
}
