#pragma once

#include <Core/Actions/IAction.hpp>
#include <Features/ActionIds.hpp>

#include <cstdint>
#include <utility>

namespace sw::features
{
	/// @brief Shoots one random unit at a distance within [minRange, maxRange]
	class RangedAttack final : public core::IAction
	{
	public:
		struct Params
		{
			uint32_t damage{};
			uint32_t minRange{2};
			uint32_t maxRange{2};
			/// Shooting is impossible while another unit stands in an adjacent cell
			bool blockedByAdjacentUnits{false};
		};

	private:
		Params _params;

	public:
		explicit RangedAttack(Params params) :
				_params(std::move(params))
		{}

		std::string_view id() const override
		{
			return action_id::RangedAttack;
		}

		[[nodiscard]] bool tryExecute(core::ActionContext& context) override;
	};
}
