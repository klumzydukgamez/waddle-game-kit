# Copyright (c) 2026 Klumzy Duk Gamez
# See LICENSE.md for terms.

from .color import *
from .print import *
from .path import *

import subprocess

class command:
    def __init__(self, args: list[str], cwd: str = path.CWD) -> None:
        assert len(args) > 0, "Command must contain atleast one arg."
        self.args: list[str] = args
        self.cwd: str = cwd

    def __str__(self) -> str:
        output: str = ""
        for i, arg in enumerate(self.args):
            if i == len(self.args) - 1:
                output += arg
            else:
                output += f"{arg} "
        return output

    def run(self) -> int:
        result = subprocess.run(
            self.args, shell=True, cwd=self.cwd, capture_output=True, text=True
        )
        print(color.CYAN + f"[WGK] Running command: {self}")
        print(color.MAGENTA + "[WGK][CMD] stdout: ")
        print(color.WHITE + result.stdout, end="")
        print(color.MAGENTA + "[WGK][CMD] stderr: ")
        print(color.YELLOW + result.stderr, end="")
        if result.returncode:
            print(color.RED + f"[WGK][CMD] Failed to run command: {self}")
        else:
            print(color.GREEN + f"[WGK][CMD] Successfully ran command: {self}")
        return result.returncode

__all__ = [
    "command"
]
