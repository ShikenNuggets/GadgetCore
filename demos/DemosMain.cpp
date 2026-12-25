#include <iostream>
#include <print>

#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL_main.h>

#include <GCore/Logger.hpp>

#include "Demo1.hpp"
#include "Demo2.hpp"
#include "Demo3.hpp"
#include "Demo4.hpp"

namespace 
{
	GadgetCoreDemos::DemoBase* CreateDemo(int argc, char* argv[])
	{
		#ifdef GADGET_PLATFORM_TYPE_PC
		std::string input;
		if (argc > 1)
		{
			input = std::span<char*>(argv, argc)[1];
		}

		if (input.empty())
		{
			std::println("Pick a Demo: ");
			std::println("[1] Basic Window");
			std::println("[2] Breakout Game");
			std::println("[3] 3D Graphics");
			std::println("[4] GUI");
			std::cin >> input;
		}

		//if (input.contains('1'))
		//{
			return new GadgetCoreDemos::Demo1();
		//}
		
		//if (input.contains('2'))
		//{
		//	return new GadgetCoreDemos::Demo2();
		//}

		//if (input.contains('3'))
		//{
		//	return new GadgetCoreDemos::Demo3();
		//}

		//if (input.contains('4'))
		//{
		//	return new GadgetCoreDemos::Demo4();
		//}
		
		//std::println("No valid demo selected, exiting.");
		//return nullptr;
	#else
		return new GadgetCoreDemos::Demo1(); // TODO - Let the user select the demo with a GUI
	#endif //GADGET_PLATFORM_TYPE_PC
	}
}

SDL_AppResult SDL_AppInit(void** appstate, int argc, char* argv[])
{
	Gadget::Logger::SimpleInit(Gadget::Logger::Mode::StdOut, Gadget::Logger::Severity::Verbose, {});

	auto* demoPtr = CreateDemo(argc, argv);
	if (demoPtr == nullptr)
	{
		return SDL_APP_FAILURE;
	}

	*appstate = static_cast<void*>(demoPtr);
	return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void* appstate, SDL_Event* event)
{
	if (appstate == nullptr || event == nullptr)
	{
		return SDL_APP_CONTINUE;
	}

	auto* demoPtr = static_cast<GadgetCoreDemos::DemoBase*>(appstate);
	return demoPtr->OnEvent(*event);
}

SDL_AppResult SDL_AppIterate(void* appstate)
{
	if (appstate == nullptr)
	{
		return SDL_APP_CONTINUE;
	}

	auto* demoPtr = static_cast<GadgetCoreDemos::DemoBase*>(appstate);
	return demoPtr->Iterate();
}

void SDL_AppQuit(void* appstate, [[maybe_unused]] SDL_AppResult result)
{
	delete static_cast<GadgetCoreDemos::DemoBase*>(appstate);
}
