#include "Engine.h"
#include <iostream>
#include <string>
#include "classdescriptordata.h"

void Engine::SetupConsole() noexcept
{
    AllocConsole();
    SetConsoleTitleA("Console");

    FILE* file;
    freopen_s(&file, "CONOUT$", "w", stdout);
    freopen_s(&file, "CONOUT$", "w", stderr);
    freopen_s(&file, "CONIN$", "r", stdin);

    HANDLE Console = GetStdHandle(STD_OUTPUT_HANDLE);

    DWORD Mode = 0;
    GetConsoleMode(Console, &Mode);
    SetConsoleMode(Console, Mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
}

void Engine::CommandLoop() noexcept
{
    std::string Command;
    std::string Argument;

    while (true)
    {
        std::cout << "> ";

        if (!std::getline(std::cin, Command)) break;

        std::stringstream Stream(Command);

        Stream >> Command >> Argument;

        if (Command == "exit")
        {
            break;
        }
        else if (Command == "help")
        {
            std::cout << "Available commands:\n";
            std::cout << "  help - Show commands\n";
            std::cout << "  exit - Exit command loop\n";
        }
        else if (Command == "ClassName")
        {
            if (Argument.empty())
            {
                std::cout << "Invalid Argument";
                continue;
            }

            uintptr_t Address = std::stoull(Argument, nullptr, 16);


            auto desc = ClassDescriptor::get(Address);

            const char* name = desc->getClassName();

            auto id = desc->getClassID();

            std::cout << "ID: " << id << "\n";
            std::cout << "Name: " << name << "\n";
        }
        else
        {
            std::cout << "Unknown command: " << Command << '\n';
        }
    }
}

Engine::~Engine() noexcept
{
    fclose(stdout);
    fclose(stderr);
    fclose(stdin);

    FreeConsole();
}