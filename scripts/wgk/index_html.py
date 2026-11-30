# Copyright (c) 2026 Klumzy Duk Gamez
# See LICENSE.md for terms.

import string
import colorama

from .config import *

def generate_index_html(config: config_t, path: str) -> bool:
    template: string.Template = string.Template("""<!--
Copyright (c) 2026 Klumzy Duk Gamez
See LICENSE.md for terms.
-->

<!-- This is a generated file, do not edit! -->

<!DOCTYPE html>
<html>

<head>
    <meta charset="utf-8">
    <meta http-equiv="Content-Type" content="text/html; charset=utf-8">
    <style>
        html, body {
            height: 100%;
            margin: 0;
            padding: 0;
        }
        body {
            display: flex;
            justify-content: center;
            align-items: center;
            height: 100vh;
            background: #111;
        }
        canvas {
            display: block;
        }
    </style>
</head>

<body>
    <canvas id="canvas" oncontextmenu="event.preventDefault()"></canvas>
    <script type='text/javascript'>
        var Module = {
            canvas: (function() { return document.getElementById('canvas'); })()
        };
    </script> 
    <script src="$project_name.js"></script>
    
</body>

</html>
""")
    contents: str = template.substitute(project_name=config["project"]["name"])
    try:
        with open(path, "w") as file:
            file.write(contents)
            return True
    except Exception:
        print(
            colorama.Fore.RED
            + f"[WGK] Unknown exception when writing index_html file at location \"{path}\""
        )
        return False

__all__ = ["generate_index_html"]
