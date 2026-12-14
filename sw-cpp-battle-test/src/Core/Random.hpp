#pragma once

#include <cstddef>
#include <cstdint>
#include <random>
#include <stdexcept>
#include <vector>

namespace sw::core
{
	class IRandom
	{
	public:
		virtual ~IRandom() = default;

		/// @return uniformly distributed value in [0, count)
		[[nodiscard]] virtual size_t nextIndex(size_t count) = 0;
	};

	class DefaultRandom final : public IRandom
	{
	private:
		std::mt19937 _engine;

	public:
		DefaultRandom() :
				_engine(std::random_device{}())
		{}

		explicit DefaultRandom(uint32_t seed) :
				_engine(seed)
		{}

		size_t nextIndex(size_t count) override
		{
			std::uniform_int_distribution<size_t> distribution(0, count - 1);
			return distribution(_engine);
		}
	};

	template <class T>
	[[nodiscard]] T& pickRandom(IRandom& random, std::vector<T>& items)
	{
		if (items.empty())
		{
			throw std::logic_error("pickRandom on empty collection");
		}
		return items[random.nextIndex(items.size())];
	}
}
