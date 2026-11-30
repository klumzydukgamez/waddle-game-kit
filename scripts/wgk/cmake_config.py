# Copyright (c) 2026 Klumzy Duk Gamez
# See LICENSE.md for terms.

from .config import *
from .command import *
from . import defaults

def construct_cmake_config_command(
        config: config_t,
        build_output_path: str = defaults.build_output_path
    ) -> command_t:
    command: command_t = ["emcmake", "cmake", "..", "--fresh"]

    command.append(f"-G{config['build']['generator']}")
    command.append(f"-DCMAKE_INSTALL_PREFIX={build_output_path}")

    options: dict[str, tuple[str, str]] = {
        "WGK_CONFIG_PROJECT_NAME": ("project", "name")
    }

    for key, value in options.items():
        command.append(f"-D{key}={config[value[0]][value[1]]}")

    return command

__all__ = ["construct_cmake_config_command"]
