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
            width: 100%;
            height: 100%;
            margin: 0;
            padding: 0;
            overflow: hidden;
            background-color: #111;
        }
        canvas {
            display: block;
            width: 100vw;
            height: 100vh;
            outline: none;
            image-rendering: pixelated;
            image-rendering: crisp-edges;
        }
    </style>
</head>

<body>
    <canvas id="canvas" oncontextmenu="event.preventDefault()"></canvas>
    <script type='text/javascript'>
        window.addEventListener('keydown', function(e) {
            if (((e.ctrlKey || e.metaKey) && e.shiftKey && ['I', 'J', 'C', 'K'].includes(e.key.toUpperCase()))) {
                e.stopImmediatePropagation();
            }
        }, true);
        var canvasElement = document.getElementById('canvas');
        var Module = {
            canvas: canvasElement,
            onRuntimeInitialized: function() {
                canvasElement.focus();
            }
        };
        canvasElement.addEventListener('click', function() {
            canvasElement.focus();
        });
    </script>
    <script async type="text/javascript" src="$project_name.js"></script>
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
