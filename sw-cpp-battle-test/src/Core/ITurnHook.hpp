#pragma once

namespace sw::core
{
	class Simulation;

	class ITurnHook
	{
	public:
		virtual ~ITurnHook() = default;

		virtual void onTurnStart(Simulation&) {}

		/// @brief Called after all units acted and before dead units are removed
		virtual void onTurnEnd(Simulation&) {}
	};
}
