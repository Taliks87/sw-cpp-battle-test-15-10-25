#pragma once

#include <string_view>

namespace sw::core
{
	struct ModuleContext;

	/// @brief Self-contained feature: registers its commands, guards, rules and hooks
	class IModule
	{
	public:
		virtual ~IModule() = default;

		virtual std::string_view name() const = 0;
		virtual void install(ModuleContext& context) = 0;
	};
}
