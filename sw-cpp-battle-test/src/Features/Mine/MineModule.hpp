#pragma once

#include <Core/Modules/IModule.hpp>

namespace sw::features
{
	/// @brief SPAWN_MINE: no HP, blocks no cell, cannot be attacked. Blows up the turn after a unit
	/// enters radius 2, hitting every unit within radius 3
	class MineModule final : public core::IModule
	{
	public:
		std::string_view name() const override
		{
			return "Mine";
		}

		void install(core::ModuleContext& context) override;
	};
}
