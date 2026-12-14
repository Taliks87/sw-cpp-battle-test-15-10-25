#pragma once

#include "Types.hpp"

#include <concepts>
#include <memory>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <typeindex>
#include <unordered_map>
#include <utility>

namespace sw::core
{
	template <class T>
	concept Component = std::movable<T> && std::is_object_v<T> && !std::is_array_v<T>;

	/// @brief Simulation object: an id plus a set of data components, at most one per type
	class Entity
	{
	private:
		struct IComponentHolder
		{
			virtual ~IComponentHolder() = default;
		};

		template <class T>
		struct ComponentHolder final : IComponentHolder
		{
			template <class... Args>
			explicit ComponentHolder(Args&&... args) :
					value{std::forward<Args>(args)...}
			{}

			T value;
		};

		EntityId _id;
		bool _removalScheduled{false};
		std::unordered_map<std::type_index, std::unique_ptr<IComponentHolder>> _components;

	public:
		explicit Entity(EntityId id) :
				_id(id)
		{}

		Entity(const Entity&) = delete;
		Entity& operator=(const Entity&) = delete;

		EntityId id() const
		{
			return _id;
		}

		/// @note Replaces the existing component of the same type
		template <Component T, class... Args>
		T& add(Args&&... args)
		{
			auto holder = std::make_unique<ComponentHolder<T>>(std::forward<Args>(args)...);
			T& value = holder->value;
			_components[std::type_index(typeid(T))] = std::move(holder);
			return value;
		}

		template <Component T>
		T* tryGet()
		{
			return const_cast<T*>(static_cast<const Entity*>(this)->tryGet<T>());
		}

		template <Component T>
		const T* tryGet() const
		{
			auto it = _components.find(std::type_index(typeid(T)));
			return it == _components.end() ? nullptr : &static_cast<const ComponentHolder<T>&>(*it->second).value;
		}

		template <Component T>
		T& get()
		{
			if (auto* component = tryGet<T>())
			{
				return *component;
			}
			throw std::logic_error("Entity " + std::to_string(_id) + " has no component " + typeid(T).name());
		}

		template <Component T>
		const T& get() const
		{
			if (const auto* component = tryGet<T>())
			{
				return *component;
			}
			throw std::logic_error("Entity " + std::to_string(_id) + " has no component " + typeid(T).name());
		}

		template <Component T>
		bool has() const
		{
			return _components.contains(std::type_index(typeid(T)));
		}

		template <Component T>
		void remove()
		{
			_components.erase(std::type_index(typeid(T)));
		}

		/// @brief Entity stays in the world until the end of the current turn
		void scheduleRemoval()
		{
			_removalScheduled = true;
		}

		bool isRemovalScheduled() const
		{
			return _removalScheduled;
		}
	};
}
