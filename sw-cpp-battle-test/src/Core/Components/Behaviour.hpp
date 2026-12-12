#pragma once

#include <Core/Actions/IAction.hpp>

#include <concepts>
#include <memory>
#include <string_view>
#include <utility>
#include <vector>


namespace sw::core
{
	/// @brief Actions in priority order: the first one that succeeds ends the unit's turn
	struct Behaviour
	{
		std::vector<std::unique_ptr<IAction>> actions;

		template <typename TAction, typename... Args>
			requires std::derived_from<TAction, IAction>
		Behaviour& add(Args&&... args)
		{
			actions.push_back(std::make_unique<TAction>(std::forward<Args>(args)...));
			return *this;
		}

		bool hasAction(std::string_view actionId) const
		{
			for (const auto& action : actions)
			{
				if (action->id() == actionId)
				{
					return true;
				}
			}
			return false;
		}
	};
}
