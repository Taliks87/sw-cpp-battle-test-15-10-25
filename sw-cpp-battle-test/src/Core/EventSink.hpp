#pragma once

#include <IO/System/EventLog.hpp>

#include <cstdint>
#include <utility>

namespace sw::core
{
	/// @brief Writes events to the log stamped with the current simulation tick
	class EventSink
	{
	private:
		EventLog& _log;
		uint64_t _tick{1};

	public:
		explicit EventSink(EventLog& log) :
				_log(log)
		{}

		uint64_t tick() const
		{
			return _tick;
		}

		void setTick(uint64_t tick)
		{
			_tick = tick;
		}

		template <class TEvent>
		void emit(TEvent event)
		{
			_log.log(_tick, std::move(event));
		}
	};
}
