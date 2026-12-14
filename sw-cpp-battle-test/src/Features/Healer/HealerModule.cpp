#include "HealerModule.hpp"

#include <Core/Components/Behaviour.hpp>
#include <Core/Components/Movement.hpp>
#include <Core/Modules/ModuleContext.hpp>
#include <Features/Common/Heal.hpp>
#include <Features/Common/MaxHp.hpp>
#include <Features/March/MoveToMarchTarget.hpp>
#include <IO/Commands/SpawnHealer.hpp>

namespace sw::features
{
	namespace
	{
		constexpr uint32_t MinorHealRadius = 2;

		void spawnHealer(core::Simulation& simulation, const io::SpawnHealer& command)
		{
			core::Entity& unit
				= simulation.spawn({.id = command.unitId, .unitType = "Healer", .cell = {command.x, command.y}});

			giveHealth(unit, command.hp);
			unit.add<core::Movement>(1u);
			unit.add<core::Behaviour>()
				.add<Heal>(Heal::Params{.amount = command.spirit, .radius = MinorHealRadius})
				.add<MoveToMarchTarget>();
		}
	}

	void HealerModule::install(core::ModuleContext& context)
	{
		auto& simulation = context.simulation;
		context.commands.add<io::SpawnHealer>([&simulation](io::SpawnHealer command)
											  { spawnHealer(simulation, command); });
	}
}
