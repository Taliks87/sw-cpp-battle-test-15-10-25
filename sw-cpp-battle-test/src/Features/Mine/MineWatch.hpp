#pragma once

#include <Core/Actions/IAction.hpp>
#include <Features/ActionIds.hpp>

namespace sw::features
{
	/// @brief Succeeds while a unit is inside the trigger radius so the simulation does not stop.
	/// The fuse is armed by MineFuseHook at the end of the turn, after everyone has moved.
	class MineWatch final : public core::IAction
	{
	public:
		std::string_view id() const override
		{
			return action_id::MineWatch;
		}

		[[nodiscard]]
		bool tryExecute(core::ActionContext& context) override;
	};
}
