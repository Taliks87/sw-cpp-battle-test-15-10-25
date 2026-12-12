#include "EnergyModule.hpp"

#include "Energy.hpp"

#include <Core/Actions/IAction.hpp>
#include <Core/Modules/ModuleContext.hpp>
#include <algorithm>
#include <memory>

namespace sw::features
{
	namespace
	{
		class EnergyGuard final : public core::IActionGuard
		{
		public:
			core::GuardDecision check(const core::Entity& self, const core::IAction& action) const override
			{
				using enum core::GuardDecision;

				const auto* energy = self.tryGet<Energy>();
				const auto* costs = self.tryGet<EnergyCosts>();
				if (energy == nullptr || costs == nullptr)
				{
					return Allow;
				}

				const uint32_t cost = costs->costOf(action.id());
				if (cost <= energy->current)
				{
					return Allow;
				}
				const bool affordableLater = energy->regenPerTurn > 0 && cost <= energy->max;
				return affordableLater ? Wait : Deny;
			}

			void onExecuted(core::Entity& self, const core::IAction& action) override
			{
				auto* energy = self.tryGet<Energy>();
				const auto* costs = self.tryGet<EnergyCosts>();
				if (energy != nullptr && costs != nullptr)
				{
					energy->current -= std::min(energy->current, costs->costOf(action.id()));
				}
			}
		};

		class EnergyRegeneration final : public core::ITurnHook
		{
		public:
			void onTurnStart(core::Simulation& simulation) override
			{
				for (const auto& entity : simulation.world().entities())
				{
					if (auto* energy = entity->tryGet<Energy>())
					{
						energy->current = std::min(energy->max, energy->current + energy->regenPerTurn);
					}
				}
			}
		};
	}

	void EnergyModule::install(core::ModuleContext& context)
	{
		context.simulation.addActionGuard(std::make_unique<EnergyGuard>());
		context.simulation.addTurnHook(std::make_unique<EnergyRegeneration>());
	}
}
