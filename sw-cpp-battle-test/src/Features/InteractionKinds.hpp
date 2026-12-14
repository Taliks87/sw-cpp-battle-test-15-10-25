#pragma once

#include <string_view>

namespace sw::features
{
	using InteractionKind = std::string_view;

	namespace interaction_kind
	{
		inline constexpr InteractionKind Melee = "Melee";
		inline constexpr InteractionKind Ranged = "Ranged";
		inline constexpr InteractionKind Support = "Support";
		inline constexpr InteractionKind Area = "Area";
	}
}
