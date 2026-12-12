#pragma once

#include "Actions/IActionGuard.hpp"
#include "EventSink.hpp"
#include "GridMap.hpp"
#include "ITurnHook.hpp"
#include "Random.hpp"
#include "Targeting/ITargetRule.hpp"
#include "World.hpp"

#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace sw::core
{
	struct SpawnRequest
	{
		EntityId id{};
		std::string unitType;
		Cell cell;
		bool occupiesCell{true};
	};

	/// @brief Turn-based loop over the world plus the extension points features plug into
	class Simulation
	{
	private:
		enum class TurnResult
		{
			Idle,
			Waiting,
			Acted
		};

		EventSink _events;
		std::unique_ptr<IRandom> _random;
		World _world;
		std::optional<GridMap> _map;
		std::vector<std::unique_ptr<IActionGuard>> _actionGuards;
		std::vector<std::unique_ptr<ITargetRule>> _targetRules;
		std::vector<std::unique_ptr<ITurnHook>> _turnHooks;
		uint64_t _maxTicks;

	public:
		static constexpr uint64_t DefaultMaxTicks = 100'000;

		Simulation(EventLog& log, std::unique_ptr<IRandom> random, uint64_t maxTicks = DefaultMaxTicks);

		void createMap(uint32_t width, uint32_t height);

		/// @throws std::runtime_error if the map is not created yet
		GridMap& map();

		World& world()
		{
			return _world;
		}

		EventSink& events()
		{
			return _events;
		}

		IRandom& random()
		{
			return *_random;
		}

		/// @brief Creates an entity with Position (and OccupiesCell) and logs UNIT_SPAWNED
		Entity& spawn(const SpawnRequest& request);

		/// @throws std::runtime_error if there is no entity with this id
		Entity& entity(EntityId id);

		/// @brief Whether the entity may stand on the cell (inside the map and not blocked for it)
		[[nodiscard]] bool canEnter(const Entity& entity, Cell cell) const;

		/// @brief Moves the entity one step and logs UNIT_MOVED
		/// @return false if the cell cannot be entered
		[[nodiscard]] bool moveTo(Entity& entity, Cell cell);

		void addActionGuard(std::unique_ptr<IActionGuard> guard);
		void addTargetRule(std::unique_ptr<ITargetRule> rule);
		void addTurnHook(std::unique_ptr<ITurnHook> hook);

		const std::vector<std::unique_ptr<ITargetRule>>& targetRules() const
		{
			return _targetRules;
		}

		/// @brief Plays turns until one unit is left or nobody can act anymore
		void run();

	private:
		bool isOver() const;
		bool playTurn();
		TurnResult playUnit(Entity& entity);
		GuardDecision checkGuards(const Entity& entity, const IAction& action) const;
		void removeFinishedEntities();
	};
}
