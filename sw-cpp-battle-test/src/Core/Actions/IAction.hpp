#pragma once

#include <string_view>

namespace sw::core
{
	class Entity;
	class Simulation;

	struct ActionContext
	{
		Simulation& simulation;
		Entity& self;
	};

	/// @brief One possible action of a unit in its turn (Strategy)
	class IAction
	{
	public:
		virtual ~IAction() = default;

		/// @brief Stable key for guards and cost tables; features define their own string ids
		virtual std::string_view id() const = 0;

		/// @return true if the action was performed and the unit's turn is over
		[[nodiscard]] virtual bool tryExecute(ActionContext& context) = 0;
	};
}
