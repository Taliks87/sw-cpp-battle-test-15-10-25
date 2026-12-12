#pragma once

#include <Core/Modules/IModule.hpp>

namespace sw::features
{
	/// @brief Actions cost energy, energy regenerates at the start of every turn.
	/// Units without the Energy component are not affected.
	class EnergyModule final : public core::IModule
	{
	public:
		std::string_view name() const override
		{
			return "Energy";
		}

		void install(core::ModuleContext& context) override;
	};
}
