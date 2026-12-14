#pragma once

#include <Core/Modules/IModule.hpp>

namespace sw::features
{
	/// @brief SPAWN_HEALER: minor heal of a wounded unit within radius 2, otherwise marches
	class HealerModule final : public core::IModule
	{
	public:
		std::string_view name() const override
		{
			return "Healer";
		}

		void install(core::ModuleContext& context) override;
	};
}
