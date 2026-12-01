# Copyright (c) 2026 Klumzy Duk Gamez
# See LICENSE.md for terms.

from .log import *
from .file import *

def verify_config(config: toml_contents_t) -> bool:
    result: bool = True
    required: dict[str, list[str] | None] = {
        "project": ["name"],
        "build": ["generator"]
    }
    for key, value in required.items():
        if key not in config:
            log(color.YELLOW, "Failed to find \"{key}\" in config")
            result = False
        if value:
            for i in value:
                if i not in config[key]:
                    log(color.YELLOW, "Failed to find \"{key}.{i}\" in config")
                    result = False
    return result
