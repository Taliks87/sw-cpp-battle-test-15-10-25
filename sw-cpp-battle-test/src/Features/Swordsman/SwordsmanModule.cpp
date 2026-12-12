#include "SwordsmanModule.hpp"

#include <Core/Components/Behaviour.hpp>
#include <Core/Components/Health.hpp>
#include <Core/Components/Movement.hpp>
#include <Core/Modules/ModuleContext.hpp>
#include <Features/Common/MeleeAttack.hpp>
#include <Features/March/MoveToMarchTarget.hpp>
#include <IO/Commands/SpawnSwordsman.hpp>

namespace sw::features
{
	namespace
	{
		void spawnSwordsman(core::Simulation& simulation, const io::SpawnSwordsman& command)
		{
			core::Entity& unit = simulation.spawn(
				{.id = command.unitId,
				 .unitType = "Swordsman",
				 .cell = {command.x, command.y}});

			unit.add<core::Health>(static_cast<int32_t>(command.hp));
			unit.add<core::Movement>(1u);
			unit.add<core::Behaviour>()
				.add<MeleeAttack>(MeleeAttack::Params{.damage = command.strength})
				.add<MoveToMarchTarget>();
		}
	}

	void SwordsmanModule::install(core::ModuleContext& context)
	{
		auto& simulation = context.simulation;
		context.commands.add<io::SpawnSwordsman>([&simulation](io::SpawnSwordsman command)
												 { spawnSwordsman(simulation, command); });
	}
}
