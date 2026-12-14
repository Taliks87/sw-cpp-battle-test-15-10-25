#pragma once

#include <Core/Targeting/ITargetRule.hpp>

namespace sw::features
{
	/// @brief Flying units are immune to melee. Ranged min and max range against them are reduced by 1
	class FlyingTargetRule final : public core::ITargetRule
	{
	public:
		bool allows(const core::Interaction& interaction) const override;
		int32_t rangeShift(const core::Interaction& interaction) const override;
	};
}
