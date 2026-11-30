# Copyright (c) 2026 Klumzy Duk Gamez
# See LICENSE.md for terms.

from typing import Any

import tomllib
import colorama

type config_t = dict[str, Any]

def load_config(path: str) -> config_t:
    try:
        with open(path, "rb") as file:
            return tomllib.load(file)
    except FileNotFoundError:
        print(colorama.Fore.RED + f"[WGK] No config file exists at location \"{path}\"")
        return {}
    except tomllib.TOMLDecodeError:
        print(
            colorama.Fore.RED
            + f"[WGK] Failed to parse config file at location \"{path}\""
        )
        return {}
    except Exception:
        print(
            colorama.Fore.RED
            + f"[WGK] Unknown exception when loading config file at location \"{path}\""
        )
        return {}

def verify_config(config: config_t) -> bool:
    result: bool = True
    required: dict[str, list[str] | None] = {
        "project": ["name"],
        "build": ["generator"],
    }

    for key, value in required.items():
        if key not in config:
            print(colorama.Fore.RED + f"[WGK] No \"{key}\" found in config")
            result = False
        if value:
            for i in value:
                if i not in config[key]:
                    print(colorama.Fore.RED + f"[WGK] No \"{key}.{i}\" found in config")
                    result = True

    return result

__all__ = ["config_t", "load_config", "verify_config"]
