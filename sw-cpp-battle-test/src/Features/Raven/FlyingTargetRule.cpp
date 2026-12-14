#include "FlyingTargetRule.hpp"

#include "Flying.hpp"

#include <Core/Entity.hpp>
#include <Features/InteractionKinds.hpp>

namespace sw::features
{
	bool FlyingTargetRule::allows(const core::Interaction& interaction) const
	{
		return interaction.kind != interaction_kind::Melee || !interaction.target.has<Flying>();
	}

	int32_t FlyingTargetRule::rangeShift(const core::Interaction& interaction) const
	{
		if (interaction.kind == interaction_kind::Ranged && interaction.target.has<Flying>())
		{
			return -1;
		}
		return 0;
	}
}
