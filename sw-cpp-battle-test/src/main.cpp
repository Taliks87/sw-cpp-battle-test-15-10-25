#include <Core/Application.hpp>
#include <Features/Modules.hpp>
#include <exception>
#include <fstream>
#include <iostream>

int main(int argc, char** argv)
{
	using namespace sw;

	try
	{
		if (argc != 2)
		{
			throw std::runtime_error("No file specified in command line argument");
		}

		std::ifstream file(argv[1]);
		if (!file)
		{
			throw std::runtime_error("File not found - " + std::string(argv[1]));
		}

		core::runScenario(file, features::makeEnabledModules());
	}
	catch (const std::exception& error)
	{
		std::cerr << "Error: " << error.what() << '\n';
		return 1;
	}

	return 0;
}
