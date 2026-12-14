#include "Modules.hpp"

#include "Healer/HealerModule.hpp"
#include "Hunter/HunterModule.hpp"
#include "March/MarchModule.hpp"
#include "Mine/MineModule.hpp"
#include "Raven/RavenModule.hpp"
#include "Swordsman/SwordsmanModule.hpp"
#include "Tower/TowerModule.hpp"

namespace sw::features
{
	core::Modules makeEnabledModules()
	{
		core::Modules modules;
		modules.push_back(std::make_unique<MarchModule>());
		modules.push_back(std::make_unique<SwordsmanModule>());
		modules.push_back(std::make_unique<HunterModule>());
		modules.push_back(std::make_unique<TowerModule>());
		modules.push_back(std::make_unique<HealerModule>());
		modules.push_back(std::make_unique<RavenModule>());
		modules.push_back(std::make_unique<MineModule>());
		return modules;
	}
}
