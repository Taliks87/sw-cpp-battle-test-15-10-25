#pragma once

#include <Core/Actions/IAction.hpp>
#include <Features/ActionIds.hpp>

#include <cstdint>
#include <utility>

namespace sw::features
{
	/// @brief Hits one random unit in an adjacent cell
	class MeleeAttack final : public core::IAction
	{
	public:
		struct Params
		{
			uint32_t damage{};
		};

	private:
		Params _params;

	public:
		explicit MeleeAttack(Params params) :
				_params(std::move(params))
		{}

		std::string_view id() const override
		{
			return action_id::MeleeAttack;
		}

		[[nodiscard]] bool tryExecute(core::ActionContext& context) override;
	};
}
