# Copyright (c) 2026 Klumzy Duk Gamez
# See LICENSE.md for terms.

from .config import *
from .command import *

def construct_cmake_build_command(
        config: config_t,
    ) -> command_t:
    command: command_t = ["cmake", "--build", "."]
    return command

__all__ = ["construct_cmake_build_command"]
