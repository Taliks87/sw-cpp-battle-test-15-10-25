#pragma once

#include <Core/Modules/IModule.hpp>

namespace sw::features
{
	/// @brief SPAWN_HUNTER: swift shot, otherwise shadow strike, otherwise marches
	class HunterModule final : public core::IModule
	{
	public:
		std::string_view name() const override
		{
			return "Hunter";
		}

		void install(core::ModuleContext& context) override;
	};
}
