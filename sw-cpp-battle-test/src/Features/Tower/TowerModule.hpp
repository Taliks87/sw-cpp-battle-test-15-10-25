#pragma once

#include <Core/Modules/IModule.hpp>

namespace sw::features
{
	/// @brief SPAWN_TOWER: aimed shot at a unit 2 to 5 cells away. The tower never moves
	class TowerModule final : public core::IModule
	{
	public:
		std::string_view name() const override
		{
			return "Tower";
		}

		void install(core::ModuleContext& context) override;
	};
}
