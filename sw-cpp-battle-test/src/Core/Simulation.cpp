#include "Simulation.hpp"

#include "Components/Behaviour.hpp"
#include "Components/Health.hpp"
#include "Components/OccupiesCell.hpp"
#include "Components/Position.hpp"
#include "Components/UnitType.hpp"

#include <IO/Events/MapCreated.hpp>
#include <IO/Events/UnitDied.hpp>
#include <IO/Events/UnitMoved.hpp>
#include <IO/Events/UnitSpawned.hpp>
#include <stdexcept>
#include <string>

namespace sw::core
{
	Simulation::Simulation(EventLog& log, std::unique_ptr<IRandom> random, uint64_t maxTicks) :
			_events(log),
			_random(std::move(random)),
			_maxTicks(maxTicks)
	{}

	void Simulation::createMap(uint32_t width, uint32_t height)
	{
		if (_map)
		{
			throw std::runtime_error("Map is already created");
		}
		_map.emplace(width, height);
		_events.emit(io::MapCreated{width, height});
	}

	GridMap& Simulation::map()
	{
		if (!_map)
		{
			throw std::runtime_error("Map is not created: CREATE_MAP must be the first command");
		}
		return *_map;
	}

	Entity& Simulation::spawn(const SpawnRequest& request)
	{
		GridMap& grid = map();
		if (!grid.contains(request.cell))
		{
			throw std::runtime_error("Unit " + std::to_string(request.id) + " is spawned outside the map");
		}
		if (request.occupiesCell && !grid.isFree(request.cell))
		{
			throw std::runtime_error("Unit " + std::to_string(request.id) + " is spawned on an occupied cell");
		}

		Entity& entity = _world.create(request.id);
		if (request.occupiesCell)
		{
			grid.occupy(request.cell, request.id);
		}
		entity.add<UnitType>(request.unitType);
		entity.add<Position>(request.cell);
		if (request.occupiesCell)
		{
			entity.add<OccupiesCell>();
		}

		_events.emit(io::UnitSpawned{request.id, request.unitType, request.cell.x, request.cell.y});
		return entity;
	}

	Entity& Simulation::entity(EntityId id)
	{
		if (auto* found = _world.find(id))
		{
			return *found;
		}
		throw std::runtime_error("Unknown unit: " + std::to_string(id));
	}

	bool Simulation::canEnter(const Entity& entity, Cell cell) const
	{
		if (!_map || !_map->contains(cell))
		{
			return false;
		}
		if (!entity.has<OccupiesCell>())
		{
			return true;
		}
		const auto occupant = _map->occupant(cell);
		return !occupant || *occupant == entity.id();
	}

	bool Simulation::moveTo(Entity& entity, Cell cell)
	{
		auto& position = entity.get<Position>();
		if (!canEnter(entity, cell))
		{
			return false;
		}

		if (entity.has<OccupiesCell>())
		{
			_map->release(position.cell);
			_map->occupy(cell, entity.id());
		}
		position.cell = cell;
		_events.emit(io::UnitMoved{entity.id(), cell.x, cell.y});
		return true;
	}

	void Simulation::addActionGuard(std::unique_ptr<IActionGuard> guard)
	{
		_actionGuards.push_back(std::move(guard));
	}

	void Simulation::addTargetRule(std::unique_ptr<ITargetRule> rule)
	{
		_targetRules.push_back(std::move(rule));
	}

	void Simulation::addTurnHook(std::unique_ptr<ITurnHook> hook)
	{
		_turnHooks.push_back(std::move(hook));
	}

	void Simulation::run()
	{
		if (!_map)
		{
			return;
		}

		while (!isOver())
		{
			_events.setTick(_events.tick() + 1);
			if (!playTurn())
			{
				break;
			}
		}
	}

	bool Simulation::isOver() const
	{
		return _world.size() <= 1 || _events.tick() >= _maxTicks;
	}

	bool Simulation::playTurn()
	{
		for (auto& hook : _turnHooks)
		{
			hook->onTurnStart(*this);
		}

		bool canContinue = false;
		// Freeze the actor list for this turn: mid-turn spawns must not act yet,
		// and must not reallocate the vector under a range-for.
		const auto& entities = _world.entities();
		const size_t count = entities.size();
		for (size_t index = 0; index < count; ++index)
		{
			Entity& entity = *entities[index];
			if (!entity.isRemovalScheduled())
			{
				canContinue |= playUnit(entity) != TurnResult::Idle;
			}
		}

		for (auto& hook : _turnHooks)
		{
			hook->onTurnEnd(*this);
		}

		removeFinishedEntities();
		return canContinue;
	}

	Simulation::TurnResult Simulation::playUnit(Entity& entity)
	{
		using enum GuardDecision;

		auto* behaviour = entity.tryGet<Behaviour>();
		if (behaviour == nullptr)
		{
			return TurnResult::Idle;
		}

		bool waiting = false;
		for (auto& action : behaviour->actions)
		{
			const GuardDecision decision = checkGuards(entity, *action);
			if (decision != Allow)
			{
				waiting |= decision == Wait;
				continue;
			}

			ActionContext context{*this, entity};
			if (action->tryExecute(context))
			{
				for (auto& guard : _actionGuards)
				{
					guard->onExecuted(entity, *action);
				}
				return TurnResult::Acted;
			}
		}
		return waiting ? TurnResult::Waiting : TurnResult::Idle;
	}

	GuardDecision Simulation::checkGuards(const Entity& entity, const IAction& action) const
	{
		using enum GuardDecision;

		GuardDecision result = Allow;
		for (const auto& guard : _actionGuards)
		{
			const GuardDecision decision = guard->check(entity, action);
			if (decision == Deny)
			{
				return Deny;
			}
			if (decision == Wait)
			{
				result = Wait;
			}
		}
		return result;
	}

	void Simulation::removeFinishedEntities()
	{
		for (const auto& entity : _world.entities())
		{
			if (const auto* health = entity->tryGet<Health>(); health != nullptr && health->hp == 0)
			{
				entity->scheduleRemoval();
			}
		}

		_world.removeScheduled(
			[this](Entity& entity)
			{
				if (entity.has<OccupiesCell>())
				{
					_map->release(entity.get<Position>().cell);
				}
				_events.emit(io::UnitDied{entity.id()});
			});
	}
}
