# Copyright (c) 2026 Klumzy Duk Gamez
# See LICENSE.md for terms.

import os

class path:
    CWD: str = os.getcwd()

    CONFIG_TOML: str = os.path.join(CWD, "config.toml")

    SOURCE: str = os.path.join(CWD, "source")

    SOURCE_GENERATED: str = os.path.join(SOURCE, "generated") 

    BUILD: str = os.path.join(CWD, "build")
    BUILD_OUT: str = os.path.join(CWD, "build_out")

__all__ = [
    "path"
]
