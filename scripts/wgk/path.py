# Copyright (c) 2026 Klumzy Duk Gamez
# See LICENSE.md for terms.

import os

class path:
    CWD: str = os.getcwd()

    CONFIG_TOML: str = os.path.join(CWD, "config.toml")
    SOURCE: str = os.path.join(CWD, "source")
    ASSETS: str = os.path.join(CWD, "assets")

    GENERATED_SOURCE: str = os.path.join(SOURCE, "wgk/generated")
    GENERATED_ASSETS_HEADER: str = os.path.join(GENERATED_SOURCE, "assets.h")
    GENERATED_ASSETS_SOURCE: str = os.path.join(GENERATED_SOURCE, "assets.cpp")

    BUILD: str = os.path.join(CWD, "build")
    BUILD_OUT: str = os.path.join(CWD, "build_out")

    INDEX_HTML: str = os.path.join(BUILD_OUT, "index.html")

__all__ = ["path"]
