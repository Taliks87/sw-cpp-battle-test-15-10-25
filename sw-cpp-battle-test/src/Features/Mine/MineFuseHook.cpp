#include "MineFuseHook.hpp"

#include "Explosive.hpp"

#include <Core/Simulation.hpp>
#include <Core/Targeting/Targeting.hpp>
#include <Features/Common/Damage.hpp>
#include <Features/InteractionKinds.hpp>

namespace sw::features
{
	namespace
	{
		void detonate(core::Simulation& simulation, core::Entity& mine)
		{
			const uint32_t power = mine.get<Explosive>().power;
			auto targets = core::findTargets(
				simulation, mine, {.kind = interaction_kind::Area, .minRange = 0, .maxRange = Explosive::BlastRadius});
			for (core::Entity* target : targets)
			{
				applyDamage(simulation, mine, *target, power);
			}
			mine.get<Explosive>().armed = false;
			mine.scheduleRemoval();
		}
	}

	void MineFuseHook::onTurnStart(core::Simulation& simulation)
	{
		const auto& entities = simulation.world().entities();
		const size_t count = entities.size();
		for (size_t index = 0; index < count; ++index)
		{
			core::Entity& entity = *entities[index];
			const auto* explosive = entity.tryGet<Explosive>();
			if (explosive == nullptr || !explosive->armed || entity.isRemovalScheduled())
			{
				continue;
			}
			detonate(simulation, entity);
		}
	}

	void MineFuseHook::onTurnEnd(core::Simulation& simulation)
	{
		const auto& entities = simulation.world().entities();
		const size_t count = entities.size();
		for (size_t index = 0; index < count; ++index)
		{
			core::Entity& entity = *entities[index];
			auto* explosive = entity.tryGet<Explosive>();
			if (explosive == nullptr || explosive->armed || entity.isRemovalScheduled())
			{
				continue;
			}
			if (core::hasUnitsNearby(simulation, entity, Explosive::TriggerRadius))
			{
				explosive->armed = true;
			}
		}
	}
}
