# Copyright (c) 2026 Klumzy Duk Gamez
# See LICENSE.md for terms.

import sys
import os
import colorama

from .config import *
from .command import *
from .index_html import *
from . import defaults
from .cmake_config import *
from .cmake_build import *
from .cmake_install import *

def build(
        config_path: str = defaults.config_path,
        build_path: str = defaults.build_path,
        build_output_path: str = defaults.build_output_path,
    ) -> bool:
    os.makedirs(build_path, exist_ok=True)
    os.makedirs(build_output_path, exist_ok=True)

    config: config_t = load_config(config_path)
    if not config:
        return False

    if not generate_index_html(config, os.path.join(build_path, "index.html")):
        return False

    result: bool = True
    if not run_command(construct_cmake_config_command(config, build_output_path), build_path):
        result = False

    if not run_command(construct_cmake_build_command(config), build_path):
        result = False

    if not run_command(construct_cmake_install_command(config), build_path):
        result = False

    return result

if __name__ == "__main__":
    colorama.init(autoreset=True)
    result: bool = build()
    sys.exit(1 if result else 0)
