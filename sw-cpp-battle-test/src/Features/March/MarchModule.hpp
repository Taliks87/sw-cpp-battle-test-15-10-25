#pragma once

#include <Core/Modules/IModule.hpp>

namespace sw::features
{
	/// @brief MARCH command; units move with the MoveToMarchTarget action
	class MarchModule final : public core::IModule
	{
	public:
		std::string_view name() const override
		{
			return "March";
		}

		void install(core::ModuleContext& context) override;
	};
}
