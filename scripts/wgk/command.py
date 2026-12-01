# Copyright (c) 2026 Klumzy Duk Gamez
# See LICENSE.md for terms.

import os
import subprocess

from .log import *

type command_t = list[str]

def log_command(command: command_t) -> None:
    for i, v in enumerate(command):
        if i == len(command) - 1:
            log_continued(color.MAGENTA, f"{v}", end="")
        else:
            log_continued(color.MAGENTA, f"{v} ", end="")
    log_continued(color.DEFAULT, "", end="")

def run_command(command: command_t, cwd: str = os.getcwd()) -> int:
    try:
        result = subprocess.run(
            command, shell=True, cwd=cwd, capture_output=True, text=True
        )
        log(color.CYAN, "stdout for command \"", end="")
        log_command(command)
        log_continued(color.CYAN, "\": ")
        log_continued(color.WHITE, result.stdout)
        log(color.CYAN, "stderr for command \"", end="")
        log_command(command)
        log_continued(color.CYAN, "\": ")
        log_continued(color.YELLOW, result.stderr)
        return result.returncode
    except Exception as e:
        log(color.RED, "Failed to run command \"", end="")
        log_command(command)
        log_continued(color.RED, f"\": {e}")
        return 1

__all__ = [
    "command_t",
    "log_command",
    "run_command"
]
