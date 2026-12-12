#pragma once

#include "Entity.hpp"

#include <functional>
#include <memory>
#include <unordered_map>
#include <vector>

namespace sw::core
{
	/// @brief Owns entities and keeps them in creation order
	class World
	{
	private:
		std::vector<std::unique_ptr<Entity>> _entities;
		std::unordered_map<EntityId, Entity*> _index;

	public:
		/// @throws std::runtime_error if the id is already taken
		Entity& create(EntityId id);

		Entity* find(EntityId id);

		size_t size() const
		{
			return _entities.size();
		}

		Entity& at(size_t index)
		{
			return *_entities.at(index);
		}

		const Entity& at(size_t index) const
		{
			return *_entities.at(index);
		}

		const std::vector<std::unique_ptr<Entity>>& entities() const
		{
			return _entities;
		}

		/// @brief Erases entities scheduled for removal, calling onRemove for each one first
		void removeScheduled(const std::function<void(Entity&)>& onRemove);
	};
}
