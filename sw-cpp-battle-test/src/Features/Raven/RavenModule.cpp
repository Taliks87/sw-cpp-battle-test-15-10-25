#include "RavenModule.hpp"

#include "Flying.hpp"
#include "FlyingTargetRule.hpp"

#include <Core/Components/Behaviour.hpp>
#include <Core/Components/Movement.hpp>
#include <Core/Modules/ModuleContext.hpp>
#include <Features/Common/MaxHp.hpp>
#include <Features/Common/MeleeAttack.hpp>
#include <Features/March/MoveToMarchTarget.hpp>
#include <IO/Commands/SpawnRaven.hpp>
#include <memory>

namespace sw::features
{
	namespace
	{
		constexpr uint32_t StepsPerTurn = 2;

		void spawnRaven(core::Simulation& simulation, const io::SpawnRaven& command)
		{
			core::Entity& unit = simulation.spawn(
				{.id = command.unitId, .unitType = "Raven", .cell = {command.x, command.y}, .occupiesCell = false});

			giveHealth(unit, command.hp);
			unit.add<core::Movement>(StepsPerTurn);
			unit.add<Flying>();
			unit.add<core::Behaviour>()
				.add<MeleeAttack>(MeleeAttack::Params{.damage = command.agility})
				.add<MoveToMarchTarget>();
		}
	}

	void RavenModule::install(core::ModuleContext& context)
	{
		auto& simulation = context.simulation;
		simulation.addTargetRule(std::make_unique<FlyingTargetRule>());
		context.commands.add<io::SpawnRaven>([&simulation](io::SpawnRaven command)
											 { spawnRaven(simulation, command); });
	}
}
