# Copyright (c) 2026 Klumzy Duk Gamez
# See LICENSE.md for terms.

import sys
import os
import string

from .log import *
from .file import *
from .command import *
from .config import *
from .path import *
from .generate import *

def build(configOverride: toml_contents_t | None = None) -> int:
    if not configOverride:
        config: toml_contents_t = load_toml(path.CONFIG_TOML)
    else:
        config: toml_contents_t = configOverride
    if not config:
        return 1
    if not configOverride and not verify_config(config):
        return 1

    generate(configOverride=config)

    os.makedirs(path.BUILD, exist_ok=True)
    os.makedirs(path.BUILD_OUT, exist_ok=True)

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
    write_str(path.INDEX_HTML, template.substitute(project_name=config["project"]["name"]))

    cmakeConfig: command_t = ["emcmake", "cmake", "..", "--fresh"]
    cmakeConfig.append(f"-G{config['build']['generator']}")
    cmakeConfig.append(f"-DCMAKE_INSTALL_PREFIX={path.BUILD_OUT}")

    options: dict[str, tuple[str, str]] = {
        "WGK_CONFIG_PROJECT_NAME": ("project", "name")
    }
    for key, value in options.items():
        cmakeConfig.append(f"-D{key}={config[value[0]][value[1]]}")

    cmakeBuild: command_t = ["cmake", "--build", "."]

    cmakeInstall: command_t = ["cmake", "--install", "."]

    run_command(cmakeConfig, cwd=path.BUILD)
    run_command(cmakeBuild, cwd=path.BUILD)
    run_command(cmakeInstall, cwd=path.BUILD)

    return 0

if __name__ == "__main__":
    sys.exit(build())

__all__ = [
    "build"
]
