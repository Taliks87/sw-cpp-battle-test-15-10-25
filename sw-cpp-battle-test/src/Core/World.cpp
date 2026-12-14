#include "World.hpp"

#include <stdexcept>
#include <string>

namespace sw::core
{
	Entity& World::create(EntityId id)
	{
		if (_index.contains(id))
		{
			throw std::runtime_error("Entity already exists: " + std::to_string(id));
		}

		auto& entity = _entities.emplace_back(std::make_unique<Entity>(id));
		_index.emplace(id, entity.get());
		return *entity;
	}

	Entity* World::find(EntityId id)
	{
		auto it = _index.find(id);
		return it == _index.end() ? nullptr : it->second;
	}

	void World::removeScheduled(const std::function<void(Entity&)>& onRemove)
	{
		for (auto& entity : _entities)
		{
			if (entity->isRemovalScheduled())
			{
				onRemove(*entity);
				_index.erase(entity->id());
			}
		}

		std::erase_if(_entities, [](const auto& entity) { return entity->isRemovalScheduled(); });
	}
}
