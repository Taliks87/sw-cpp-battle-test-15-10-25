#pragma once

#include <Core/Simulation.hpp>
#include <IO/System/CommandParser.hpp>

namespace sw::core
{
	struct ModuleContext
	{
		io::CommandParser& commands;
		Simulation& simulation;
	};
}
