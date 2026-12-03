# Copyright (c) 2026 Klumzy Duk Gamez
# See LICENSE.md for terms.

from .color import *

import builtins

def print(*args, **kwargs) -> None:
    end = kwargs.pop("end", '\n')
    builtins.print(*args, end=f"{color.DEFAULT}{end}", **kwargs)

__all__ = [
    "print"
]
