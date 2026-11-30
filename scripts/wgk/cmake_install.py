# Copyright (c) 2026 Klumzy Duk Gamez
# See LICENSE.md for terms.

from .config import *
from .command import *

def construct_cmake_install_command(
        config: config_t,
    ) -> command_t:
    command: command_t = ["cmake", "--install", "."]
    return command

__all__ = ["construct_cmake_install_command"]
