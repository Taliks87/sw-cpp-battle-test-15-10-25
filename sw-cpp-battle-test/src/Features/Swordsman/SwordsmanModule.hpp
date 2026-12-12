#pragma once

#include <Core/Modules/IModule.hpp>

namespace sw::features
{
	/// @brief SPAWN_SWORDSMAN: crushing blow on an adjacent unit, otherwise marches
	class SwordsmanModule final : public core::IModule
	{
	public:
		std::string_view name() const override
		{
			return "Swordsman";
		}

		void install(core::ModuleContext& context) override;
	};
}
