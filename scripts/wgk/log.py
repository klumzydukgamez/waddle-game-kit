# Copyright (c) 2026 Klumzy Duk Gamez
# See LICENSE.md for terms.

class color:
    RED: str = "\033[31m"
    GREEN: str = "\033[32m"
    YELLOW: str = "\033[33m"
    BLUE: str = "\033[34m"
    MAGENTA: str = "\033[35m"
    CYAN: str = "\033[36m"
    WHITE: str = "\033[37m"
    DEFAULT: str = "\033[39m"

def log(col: str, msg: str, end="\n") -> None:
    print(col + "[WGK] " + msg + color.DEFAULT, end=end)

def log_continued(col: str, msg: str, end="\n") -> None:
    print(col + msg + color.DEFAULT, end=end)

__all__ = [
    "color",
    "log",
    "log_continued"
]
