#pragma once

#include <Core/Modules/IModule.hpp>

namespace sw::features
{
	/// @brief SPAWN_RAVEN: claw strike, otherwise marches two cells. Flying, so it blocks no cell
	class RavenModule final : public core::IModule
	{
	public:
		std::string_view name() const override
		{
			return "Raven";
		}

		void install(core::ModuleContext& context) override;
	};
}
