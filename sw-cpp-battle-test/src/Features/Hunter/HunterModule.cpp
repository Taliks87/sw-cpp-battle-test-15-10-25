#include "HunterModule.hpp"

#include <Core/Components/Behaviour.hpp>
#include <Core/Components/Health.hpp>
#include <Core/Components/Movement.hpp>
#include <Core/Modules/ModuleContext.hpp>
#include <Features/Common/MeleeAttack.hpp>
#include <Features/Common/RangedAttack.hpp>
#include <Features/March/MoveToMarchTarget.hpp>
#include <IO/Commands/SpawnHunter.hpp>

namespace sw::features
{
	namespace
	{
		void spawnHunter(core::Simulation& simulation, const io::SpawnHunter& command)
		{
			core::Entity& unit = simulation.spawn(
				{.id = command.unitId, .unitType = "Hunter", .cell = {command.x, command.y}});

			unit.add<core::Health>(static_cast<int32_t>(command.hp));
			unit.add<core::Movement>(1u);
			unit.add<core::Behaviour>()
				.add<RangedAttack>(RangedAttack::Params{
					.damage = command.agility,
					.minRange = 2,
					.maxRange = command.range,
					.blockedByAdjacentUnits = true})
				.add<MeleeAttack>(MeleeAttack::Params{.damage = command.strength})
				.add<MoveToMarchTarget>();
		}
	}

	void HunterModule::install(core::ModuleContext& context)
	{
		auto& simulation = context.simulation;
		context.commands.add<io::SpawnHunter>([&simulation](io::SpawnHunter command)
											  { spawnHunter(simulation, command); });
	}
}
