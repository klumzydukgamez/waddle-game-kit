# Copyright (c) 2026 Klumzy Duk Gamez
# See LICENSE.md for terms.

from .color import *
from .print import *

import typing
import tomllib

class toml:
    def __init__(self, path: str) -> None:
        self.path: str = path
        try:
            with open(path, "rb") as file:
                self.data: dict[str, typing.Any] = tomllib.load(file)
                print(color.GREEN + f"[WGK][TOML] Successfully loaded toml file {self}")
        except Exception as e:
            print(color.RED + f"[WGK][TOML] Failed to load toml file {self}:")
            print(color.YELLOW + f"{e}\n")
            self.data: dict[str, typing.Any] = {}

    def __str__(self) -> str:
        return f"\"{self.path}\""

    def __getitem__(self, key: str) -> typing.Any:
        if not self.data:
            return None
        if not key:
            return None
        output: typing.Any = self.data
        for k in key.split("."):
            if isinstance(output, dict) and k in output:
                output = output[k]
            else:
                print(color.RED + f"[WGK][TOML] Key \"{key}\" not found in {self}")
                return None
        return output

    def __setitem__(self, key: str, value: typing.Any) -> None:
        if not key:
            print(color.RED + "[WGK][TOML] Null key")
            return

        keys = key.split(".")
        current: typing.Any = self.data
        for k in keys[:-1]:
            if k not in current or not isinstance(current[k], dict):
                current[k] = {}
            current = current[k]
        current[keys[-1]] = value

    def verify(self, data: dict[str, typing.Any]) -> bool:
        print(color.CYAN + f"[WGK] verifying toml: {self}")
        result: bool = True
        for key, value in data.items():
            if key not in self.data:
                print(color.YELLOW + f"[WGK][TOML] Key \"{key}\" not found")
                result = False
            if value:
                for v in value:
                    if v not in data[key]:
                        print(color.YELLOW + f"[WGK][TOML] Key \"{key}.{v}\" not found")
                        result = False
        if result:
            print(color.GREEN + f"[WGK][TOML] Successfully verified toml {self}")
        else:
            print(color.RED + f"[WGK][TOML] Failed to verify toml {self}")
        return result

__all__ = [
    "toml"
]
