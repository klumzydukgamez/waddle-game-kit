# Copyright (c) 2026 Klumzy Duk Gamez
# See LICENSE.md for terms.

from .color import *
from .print import *
from .path import *
from .toml import *
from .command import *

import sys
import os
import string

def generate(configOverride: toml | None = None) -> int:
    config: toml | None = configOverride
    if not configOverride:
        config = toml(path.CONFIG_TOML)
        if not config.verify({
            "project": ["name", "description"],
            "build": ["generator"]
        }):
            return 1

    os.makedirs(path.SOURCE_GENERATED, exist_ok=True)

    return 0

__all__ = [
    "generate"
]

if __name__ == "__main__":
    sys.exit(generate())
