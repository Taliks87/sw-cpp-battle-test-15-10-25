#include "Application.hpp"

#include "Modules/ModuleContext.hpp"

#include <IO/Commands/CreateMap.hpp>
#include <set>
#include <stdexcept>
#include <string>

namespace sw::core
{
	void runScenario(std::istream& scenario, const Modules& modules)
	{
		EventLog log;
		Simulation simulation(log, std::make_unique<DefaultRandom>());

		io::CommandParser commands;
		commands.add<io::CreateMap>([&simulation](io::CreateMap command)
									{ simulation.createMap(command.width, command.height); });

		ModuleContext context{commands, simulation};
		std::set<std::string_view> installed;
		for (const auto& module : modules)
		{
			if (!installed.insert(module->name()).second)
			{
				throw std::runtime_error("Module installed twice: " + std::string(module->name()));
			}
			module->install(context);
		}

		commands.parse(scenario);
		simulation.run();
	}
}
