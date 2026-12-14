#include "Modules.hpp"

#include "Hunter/HunterModule.hpp"
#include "March/MarchModule.hpp"
#include "Swordsman/SwordsmanModule.hpp"

namespace sw::features
{
	core::Modules makeEnabledModules()
	{
		core::Modules modules;
		modules.push_back(std::make_unique<MarchModule>());
		modules.push_back(std::make_unique<SwordsmanModule>());
		modules.push_back(std::make_unique<HunterModule>());
		return modules;
	}
}
