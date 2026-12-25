#include <windows.h>
#include <iostream>
#include <unordered_map>
#include <utility>
#include <string>
#include "./keys.hpp"
#include "./sqlite.hpp"
#include "./control_keys.h"
std::unordered_map<std::string, std::pair<std::string, std::string>> shortcuts;

void spawn(const std::string &command)
{
    STARTUPINFOA si{};
    si.cb = sizeof(si);

    PROCESS_INFORMATION pi{};
    std::string cmd = command;
    if (CreateProcessA(nullptr, cmd.data(), nullptr, nullptr, FALSE, CREATE_NEW_CONSOLE, nullptr, nullptr, &si, &pi))
    {
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);
    }
    else
    {
        std::wcerr << L"Process creation failed: " << GetLastError() << L'\n';
    }
}

void start_process(const std::string &identifier)
{
    auto it = shortcuts.find(identifier);

    if (it == shortcuts.end())
        return;

    spawn(it->second.first);

    std::cout << "Spawned Process: " << it->second.second << '\n';
}

std::unordered_map<int, bool> previousState;

bool isKeyPressed(int vk)
{
    bool current =
        (GetAsyncKeyState(vk) & 0x8000) != 0;

    bool previous = previousState[vk];

    previousState[vk] = current;

    return current && !previous;
}

int main()
{
    // Example shortcut configuration:

    init();
    for (Shortcut shortcut: get())
    {
        shortcuts[shortcut.shortcut] = {shortcut.exe_path_or_command, shortcut.programName};
    }
    

    std::cout << "Shortcut daemon started.\n";
    std::cout << "Press CTRL + SHIFT + ALT + ESC to exit.\n";

    bool paused = false;

    while (true)
    {
        bool ctrl =
            (GetAsyncKeyState(VK_CONTROL) & 0x8000) != 0;

        bool shift =
            (GetAsyncKeyState(VK_SHIFT) & 0x8000) != 0;

        bool alt =
            (GetAsyncKeyState(VK_MENU) & 0x8000) != 0;

        bool esc =
            (GetAsyncKeyState(EXIT) & 0x8000) != 0;

        if (ctrl && shift && alt && esc)
        {
            Beep(END_BEEP_FREQ, END_BEEP_DUR);
            std::cout << "Ending daemon...\n";
            break;
        }
        if (ctrl && shift && alt && isKeyPressed(TOGGLE))
        {
            if(!paused)Beep(PAUSE_BEEP_FREQ, PAUSE_BEEP_DUR);
            else Beep(RESUME_BEEP_FREQ, RESUME_BEEP_DUR);
            std::cout << "Daemon is now " << (!paused ? "PAUSED" : "RESUMED") << '\n';
            paused = !paused;
        }
        if (paused)
            continue;

        for (const auto &key : keys)
        {
            if (!isKeyPressed(key.first))
                continue;

            std::string identifier;

            if (ctrl && shift && alt)
                identifier = "CTRL+SHIFT+ALT+" + key.second;

            else if (ctrl && shift)
                identifier = "CTRL+SHIFT+" + key.second;

            else if (ctrl && alt)
                identifier = "CTRL+ALT+" + key.second;

            else if (alt && shift)
                identifier = "ALT+SHIFT+" + key.second;

            if (!identifier.empty())
                start_process(identifier);
        }

        Sleep(10);
    }

    return 0;
}