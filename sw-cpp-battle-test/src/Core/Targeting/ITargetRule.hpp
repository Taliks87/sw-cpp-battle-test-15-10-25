#pragma once

#include <cstdint>
#include <string_view>

namespace sw::core
{
	class Entity;

	struct Interaction
	{
		const Entity& source;
		const Entity& target;
		/// @brief Kind of interaction; features define string ids (see Features/InteractionKinds.hpp)
		std::string_view kind;
	};

	/// @brief Feature-defined rule that restricts who can be chosen as a target and from how far
	class ITargetRule
	{
	public:
		virtual ~ITargetRule() = default;

		virtual bool allows(const Interaction&) const
		{
			return true;
		}

		/// @brief Shift applied to both min and max range of the interaction
		virtual int32_t rangeShift(const Interaction&) const
		{
			return 0;
		}
	};
}
