#pragma once

#include <Core/ITurnHook.hpp>

namespace sw::features
{
	/// @brief Arms a mine at the end of a turn when a unit stands within radius 2,
	/// and detonates armed mines at the start of the next turn, before anyone acts.
	class MineFuseHook final : public core::ITurnHook
	{
	public:
		void onTurnStart(core::Simulation& simulation) override;
		void onTurnEnd(core::Simulation& simulation) override;
	};
}
