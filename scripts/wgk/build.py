# Copyright (c) 2026 Klumzy Duk Gamez
# See LICENSE.md for terms.

from .path import *
from .toml import *
from .command import *
from .generate import *

import sys
import os

def build(configOverride: toml | None = None) -> int:
    config: toml | None = configOverride
    if not configOverride:
        config = toml(path.CONFIG_TOML)
        if not config.verify({
            "project": ["name", "description"],
            "build": ["generator"]
        }):
            return 1

    os.makedirs(path.BUILD, exist_ok=True)
    os.makedirs(path.BUILD_OUT, exist_ok=True)

    generate(config)

    configCmd: command = command(
        ["emcmake", "cmake", "..", "--fresh"],
        path.BUILD
    )

    buildCmd: command = command(
        ["cmake", "--build", "."],
        path.BUILD
    )

    installCmd: command = command(
        ["cmake", "--install", "."],
        path.BUILD
    )

    configCmd.run()
    buildCmd.run()
    installCmd.run()

    return 0

__all__ = [
    "build"
]

if __name__ == "__main__":
    sys.exit(build())
