# Copyright (c) 2026 Klumzy Duk Gamez
# See LICENSE.md for terms.

import typing
import tomllib

from .log import *

type toml_contents_t = dict[str, typing.Any]

def load_str(path: str) -> str:
    try:
        with open(path, "r") as file:
            contents: str = file.read()
            log(color.GREEN, f"Read str file at location \"{path}\"")
            return contents
    except Exception as e:
        log(color.RED, f"Failed to read str file at location \"{path}\": {e}")
        return ""

def load_toml(path: str) -> toml_contents_t:
    try:
        with open(path, "rb") as file:
            contents: toml_contents_t = tomllib.load(file)
            log(color.GREEN, f"Read toml file at location \"{path}\"")
            return contents
    except Exception as e:
        log(color.RED, f"Failed to read toml file at location \"{path}\": {e}")
        return {}

def write_str(path: str, contents: str) -> None:
    try:
        with open(path, "w") as file:
            file.write(contents)
            log(color.GREEN, f"Wrote str file at location \"{path}\"")
    except Exception as e:
        log(color.RED, f"Failed to write str file at location \"{path}\": {e}")

__all__ = [
    "toml_contents_t",
    "load_str",
    "load_toml",
    "write_str"
]
