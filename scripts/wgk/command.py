# Copyright (c) 2026 Klumzy Duk Gamez
# See LICENSE.md for terms.

import os
import subprocess
import colorama

type command_t = list[str]

def print_command(command: command_t) -> None:
    for i in command:
        print(colorama.Fore.MAGENTA + f"{i} ", end="")
    print("")

def run_command(command: command_t, cwd: str = os.getcwd()) -> bool:
    try:
        result = subprocess.run(
            command, shell=True, cwd=cwd, capture_output=True, text=True
        )
        print(colorama.Fore.CYAN + "[WGK] stdout for command: ", end="")
        print_command(command)
        print(result.stdout)
        print(colorama.Fore.CYAN + "[WGK] stderr for command: ", end="")
        print_command(command)
        print(colorama.Fore.YELLOW + result.stderr)
        if result.returncode:
            return False
        else:
            return True
    except Exception:
        print(colorama.Fore.RED + "[WGK] Failed to run command: ", end="")
        print_command(command)
        return False

__all__ = ["command_t", "print_command", "run_command"]
