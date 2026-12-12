#pragma once

namespace sw::core
{
	class Entity;
	class IAction;

	enum class GuardDecision
	{
		Allow = 0,
		/// The action is blocked now but may become available in a later turn
		Wait,
		Deny
	};

	/// @brief Cross-cutting precondition for actions (resources, cooldowns, statuses)
	class IActionGuard
	{
	public:
		virtual ~IActionGuard() = default;

		virtual GuardDecision check(const Entity& self, const IAction& action) const = 0;

		/// @brief Called after the action has been performed
		virtual void onExecuted(Entity&, const IAction&) {}
	};
}
