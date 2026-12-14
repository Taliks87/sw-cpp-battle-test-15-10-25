#include "MarchModule.hpp"

#include "MarchTarget.hpp"

#include <Core/Components/Behaviour.hpp>
#include <Core/Components/Movement.hpp>
#include <Core/Components/Position.hpp>
#include <Core/Modules/ModuleContext.hpp>
#include <Features/ActionIds.hpp>
#include <IO/Commands/March.hpp>
#include <IO/Events/MarchEnded.hpp>
#include <IO/Events/MarchStarted.hpp>
#include <stdexcept>
#include <string>

namespace sw::features
{
	namespace
	{
		void startMarch(core::Simulation& simulation, const io::March& command)
		{
			core::Entity& unit = simulation.entity(command.unitId);
			if (!unit.has<core::Movement>())
			{
				throw std::runtime_error("Unit " + std::to_string(command.unitId) + " cannot move");
			}

			const auto* behaviour = unit.tryGet<core::Behaviour>();
			if (behaviour == nullptr || !behaviour->hasAction(action_id::Move))
			{
				throw std::runtime_error(
					"Unit " + std::to_string(command.unitId) + " has no move action for MARCH");
			}

			const core::Cell target{command.targetX, command.targetY};
			if (!simulation.map().contains(target))
			{
				throw std::runtime_error("March target of unit " + std::to_string(command.unitId) + " is outside the map");
			}

			const core::Cell from = unit.get<core::Position>().cell;
			simulation.events().emit(
				io::MarchStarted{unit.id(), from.x, from.y, command.targetX, command.targetY});

			if (from == target)
			{
				unit.remove<MarchTarget>();
				simulation.events().emit(io::MarchEnded{unit.id(), command.targetX, command.targetY});
				return;
			}
			unit.add<MarchTarget>(target);
		}
	}

	void MarchModule::install(core::ModuleContext& context)
	{
		auto& simulation = context.simulation;
		context.commands.add<io::March>([&simulation](io::March command) { startMarch(simulation, command); });
	}
}
