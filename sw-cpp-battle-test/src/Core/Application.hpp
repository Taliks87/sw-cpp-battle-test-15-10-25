#pragma once

#include "Modules/IModule.hpp"

#include <istream>
#include <memory>
#include <vector>

namespace sw::core
{
	using Modules = std::vector<std::unique_ptr<IModule>>;

	/// @brief Installs modules, executes the scenario commands and runs the simulation
	void runScenario(std::istream& scenario, const Modules& modules);
}
