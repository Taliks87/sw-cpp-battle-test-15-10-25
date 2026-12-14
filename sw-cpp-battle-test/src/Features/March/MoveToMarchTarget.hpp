#pragma once

#include <Core/Actions/IAction.hpp>
#include <Features/ActionIds.hpp>

namespace sw::features
{
	/// @brief Moves the unit towards its MarchTarget by up to Movement::stepsPerTurn cells
	class MoveToMarchTarget final : public core::IAction
	{
	public:
		std::string_view id() const override
		{
			return action_id::Move;
		}

		[[nodiscard]] bool tryExecute(core::ActionContext& context) override;
	};
}
