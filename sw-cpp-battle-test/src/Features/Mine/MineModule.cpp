#include "MineModule.hpp"

#include "Explosive.hpp"
#include "MineFuseHook.hpp"
#include "MineWatch.hpp"

#include <Core/Components/Behaviour.hpp>
#include <Core/Modules/ModuleContext.hpp>
#include <IO/Commands/SpawnMine.hpp>
#include <memory>

namespace sw::features
{
	namespace
	{
		void spawnMine(core::Simulation& simulation, const io::SpawnMine& command)
		{
			core::Entity& unit = simulation.spawn(
				{.id = command.unitId, .unitType = "Mine", .cell = {command.x, command.y}, .occupiesCell = false});

			unit.add<Explosive>(command.power);
			unit.add<core::Behaviour>().add<MineWatch>();
		}
	}

	void MineModule::install(core::ModuleContext& context)
	{
		auto& simulation = context.simulation;
		simulation.addTurnHook(std::make_unique<MineFuseHook>());
		context.commands.add<io::SpawnMine>([&simulation](io::SpawnMine command) { spawnMine(simulation, command); });
	}
}
