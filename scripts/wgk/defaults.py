# Copyright (c) 2026 Klumzy Duk Gamez
# See LICENSE.md for terms.

import os

config_path: str = os.path.join(os.getcwd(), "config.toml")
build_path: str = os.path.join(os.getcwd(), "build")
build_output_path: str = os.path.join(os.getcwd(), "build_out")

__all__ = [
    "config_path",
    "build_path",
    "build_output_path"
]
