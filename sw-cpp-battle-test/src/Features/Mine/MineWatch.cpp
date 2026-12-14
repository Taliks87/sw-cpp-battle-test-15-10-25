#include "MineWatch.hpp"

#include "Explosive.hpp"

#include <Core/Simulation.hpp>
#include <Core/Targeting/Targeting.hpp>

namespace sw::features
{
	bool MineWatch::tryExecute(core::ActionContext& context)
	{
		const auto* explosive = context.self.tryGet<Explosive>();
		if (explosive == nullptr || explosive->armed)
		{
			return false;
		}
		return core::hasUnitsNearby(context.simulation, context.self, Explosive::TriggerRadius);
	}
}
