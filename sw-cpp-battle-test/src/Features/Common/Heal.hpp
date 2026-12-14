#pragma once

#include <Core/Actions/IAction.hpp>
#include <Features/ActionIds.hpp>
#include <cstdint>
#include <utility>

namespace sw::features
{
	/// @brief Restores HP to one random wounded unit within the radius. Does not heal the caster
	class Heal final : public core::IAction
	{
	public:
		struct Params
		{
			uint32_t amount{};
			uint32_t radius{2};
		};

	private:
		Params _params;

	public:
		explicit Heal(Params params) :
				_params(std::move(params))
		{}

		std::string_view id() const override
		{
			return action_id::Heal;
		}

		[[nodiscard]]
		bool tryExecute(core::ActionContext& context) override;
	};
}
