#include "MoveToMarchTarget.hpp"

#include "MarchTarget.hpp"

#include <Core/Components/Movement.hpp>
#include <Core/Components/Position.hpp>
#include <Core/Simulation.hpp>
#include <IO/Events/MarchEnded.hpp>
#include <optional>
#include <utility>

namespace sw::features
{
	namespace
	{
		/// Chebyshev distance first, then squared Euclidean to prefer straight lines
		std::pair<uint32_t, int64_t> score(core::Cell from, core::Cell to)
		{
			const int64_t dx = static_cast<int64_t>(from.x) - static_cast<int64_t>(to.x);
			const int64_t dy = static_cast<int64_t>(from.y) - static_cast<int64_t>(to.y);
			return {core::distance(from, to), dx * dx + dy * dy};
		}

		/// @return the adjacent cell, or nothing when the step would leave the map
		std::optional<core::Cell> neighbor(const core::GridMap& map, core::Cell from, int dx, int dy)
		{
			const int64_t x = static_cast<int64_t>(from.x) + dx;
			const int64_t y = static_cast<int64_t>(from.y) + dy;
			if (x < 0 || y < 0 || static_cast<uint64_t>(x) >= map.width() || static_cast<uint64_t>(y) >= map.height())
			{
				return std::nullopt;
			}
			return core::Cell{static_cast<uint32_t>(x), static_cast<uint32_t>(y)};
		}

		std::optional<core::Cell> chooseStep(core::Simulation& simulation, const core::Entity& self, core::Cell from, core::Cell to)
		{
			const core::GridMap& map = simulation.map();
			std::optional<core::Cell> best;
			auto bestScore = score(from, to);
			for (int dy = -1; dy <= 1; ++dy)
			{
				for (int dx = -1; dx <= 1; ++dx)
				{
					const auto candidate = neighbor(map, from, dx, dy);
					if ((dx == 0 && dy == 0) || !candidate || !simulation.canEnter(self, *candidate))
					{
						continue;
					}
					if (const auto candidateScore = score(*candidate, to); candidateScore < bestScore)
					{
						best = candidate;
						bestScore = candidateScore;
					}
				}
			}
			return best;
		}
	}

	bool MoveToMarchTarget::tryExecute(core::ActionContext& context)
	{
		core::Entity& self = context.self;
		const auto* target = self.tryGet<MarchTarget>();
		const auto* movement = self.tryGet<core::Movement>();
		if (target == nullptr || movement == nullptr)
		{
			return false;
		}

		const core::Cell destination = target->cell;
		bool moved = false;
		for (uint32_t step = 0; step < movement->stepsPerTurn; ++step)
		{
			const auto next = chooseStep(context.simulation, self, self.get<core::Position>().cell, destination);
			if (!next || !context.simulation.moveTo(self, *next))
			{
				break;
			}
			moved = true;

			if (*next == destination)
			{
				self.remove<MarchTarget>();
				context.simulation.events().emit(io::MarchEnded{self.id(), destination.x, destination.y});
				break;
			}
		}
		return moved;
	}
}
