#pragma once

#include <string_view>

namespace sw::features
{
	using ActionId = std::string_view;

	namespace action_id
	{
		inline constexpr ActionId Move = "Move";
		inline constexpr ActionId MeleeAttack = "MeleeAttack";
		inline constexpr ActionId RangedAttack = "RangedAttack";
		inline constexpr ActionId Heal = "Heal";
		inline constexpr ActionId MineWatch = "MineWatch";
	}
}
