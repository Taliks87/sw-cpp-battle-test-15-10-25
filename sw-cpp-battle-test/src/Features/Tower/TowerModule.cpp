#include "TowerModule.hpp"

#include <Core/Components/Behaviour.hpp>
#include <Core/Modules/ModuleContext.hpp>
#include <Features/Common/MaxHp.hpp>
#include <Features/Common/RangedAttack.hpp>
#include <IO/Commands/SpawnTower.hpp>

namespace sw::features
{
	namespace
	{
		constexpr uint32_t AimedShotMinRange = 2;
		constexpr uint32_t AimedShotMaxRange = 5;

		void spawnTower(core::Simulation& simulation, const io::SpawnTower& command)
		{
			core::Entity& unit
				= simulation.spawn({.id = command.unitId, .unitType = "Tower", .cell = {command.x, command.y}});

			giveHealth(unit, command.hp);
			unit.add<core::Behaviour>().add<RangedAttack>(RangedAttack::Params{
				.damage = command.power, .minRange = AimedShotMinRange, .maxRange = AimedShotMaxRange});
		}
	}

	void TowerModule::install(core::ModuleContext& context)
	{
		auto& simulation = context.simulation;
		context.commands.add<io::SpawnTower>([&simulation](io::SpawnTower command)
											 { spawnTower(simulation, command); });
	}
}
