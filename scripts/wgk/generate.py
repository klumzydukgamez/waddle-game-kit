# Copyright (c) 2026 Klumzy Duk Gamez
# See LICENSE.md for terms.

import sys
import os
import dataclasses
import string

from .log import *
from .file import *
from .command import *
from .config import *
from .path import *

class asset_types:
    UNKNOWN: int = -1
    SHADER: int = 0
    TEXTURE: int = 1

@dataclasses.dataclass
class asset_t:
    name: str = ""
    type: int = asset_types.UNKNOWN
    files: list[str] = dataclasses.field(default_factory=list)

def construct_asset_file_path(file: str) -> str:
    return os.path.relpath(file, path.ASSETS).replace(os.sep, "/")

def construct_asset_file_doc(file: str) -> str:
    return f"/* {construct_asset_file_path(file)} */"

def construct_asset_file_code_name(file: str) -> str:
    return os.path.relpath(file, path.ASSETS).replace(os.sep, "/").replace("/", "_").replace(".", "_")

def construct_asset_doc(asset: asset_t) -> str:
    doc: str = "/* "
    for i, file in enumerate(asset.files):
        rel = construct_asset_file_path(file)
        if i == len(asset.files) - 1:
            doc += rel
        else:
            doc += f"{rel} & "
    doc += " */"
    return doc

def generate(configOverride: toml_contents_t | None = None) -> int:
    if not configOverride:
        config: toml_contents_t = load_toml(path.CONFIG_TOML)
    else:
        config: toml_contents_t = configOverride
    if not config:
        return 1
    if not configOverride and not verify_config(config):
        return 1

    assetMap: dict[str, asset_t] = {}
    for root, _, files in os.walk(path.ASSETS):
        for file in files:
            _path = os.path.join(root, file)
            _name, extension = os.path.splitext(_path)
            name = os.path.relpath(_name, path.ASSETS).replace(os.sep, "/").replace("/", "_").replace(" ", "_")
            if name not in assetMap:
                assetMap[name] = asset_t(name=name)
            assetMap[name].files.append(_path)
            extensionMap: dict[str, int] = {
                    ".vert": asset_types.SHADER,
                    ".frag": asset_types.SHADER,
                    ".png": asset_types.TEXTURE
            }
            if extension in extensionMap:
                assetMap[name].type = extensionMap[extension]
            else:
                assetMap[name].type = asset_types.UNKNOWN
    
    shaderAssets: list[asset_t] = []
    textureAssets: list[asset_t] = []
    for value in assetMap.values():
        match value.type:
            case asset_types.SHADER:
                shaderAssets.append(value)
            case asset_types.TEXTURE:
                textureAssets.append(value)
            case _:
                pass

    os.makedirs(path.GENERATED_SOURCE, exist_ok=True)
    
    assetsHeaderTemplate: str = """/* Copyright (c) 2026 Klumzy Duk Gamez
 * See LICENSE.md for terms. */

/* This is a generated file, do not edit! */

#if !defined WGK_GENERATED_ASSETS_H
#define WGK_GENERATED_ASSETS_H

#include <cstddef>
#include <cstdint>

namespace wgk::asset {

enum class shader {
$shaderAssetsHeader
    count
};

enum class texture {
$textureAssetsHeader
    count
};

namespace raw {

$rawAssetsHeader

} /* namespace raw */

} /* namespace wgk::asset */

#endif /* WGK_GENERATED_ASSETS_H */"""

    assetsSourceTemplate: str = """/* Copyright (c) 2026 Klumzy Duk Gamez
 * See LICENSE.md for terms. */

/* This is a generated file, do not edit! */

#include "wgk/generated/assets.h"

$staticRawAssetsSource

namespace wgk::asset::raw {

$rawAssetsSource

} /* namespace wgk::asset::raw */
"""

    shaderAssetsHeader: str = ""
    textureAssetsHeader: str = ""
    rawAssetsHeader: str = ""
    staticRawAssetsSource: str = ""
    rawAssetsSource: str = ""

    for shader in shaderAssets:
        shaderAssetsHeader += f"\t{shader.name},"
        if len(shader.files) > 2:
            log(color.RED, f"Too many shader files attached to shader asset \"{shader.name}\": expected 2 got {len(shader.files)}")
            continue
        if len(shader.files) < 2:
            log(color.RED, f"Too little shader files attached to shader asset \"{shader.name}\": expected 2 got {len(shader.files)}")
            continue
        for file in shader.files:
            rawAssetsHeader += f"extern const char* const {construct_asset_file_code_name(file)};\n"
            staticRawAssetsSource += f"static const char emb_{construct_asset_file_code_name(file)}[] = "
            staticRawAssetsSource += "{\n#embed \""
            staticRawAssetsSource += construct_asset_file_path(file)
            staticRawAssetsSource += "\" suffix(, 0)\n};\n"
            rawAssetsSource += f"const char* const {construct_asset_file_code_name(file)} = emb_{construct_asset_file_code_name(file)};\n"
        rawAssetsHeader += "\n"
        staticRawAssetsSource += "\n"
        rawAssetsSource += "\n"

    for texture in textureAssets:
        textureAssetsHeader += f"\t{texture.name},"
        if len(texture.files) > 1:
            log(color.RED, f"Too many png files attached to texture asset \"{texture.name}\": expected 1 got {len(texture.files)}")
            continue
        for file in texture.files:
            rawAssetsHeader += f"extern const std::uint8_t* const {construct_asset_file_code_name(file)};\n"
            rawAssetsHeader += f"extern const std::size_t {construct_asset_file_code_name(file)}_size;\n"
            staticRawAssetsSource += f"static const std::uint8_t emb_{construct_asset_file_code_name(file)}[] = "
            staticRawAssetsSource += "{\n#embed \""
            staticRawAssetsSource += construct_asset_file_path(file)
            staticRawAssetsSource += "\"\n};\n"
            rawAssetsSource += f"const std::uint8_t* const {construct_asset_file_code_name(file)} = emb_{construct_asset_file_code_name(file)};\n"
            rawAssetsSource += f"const std::size_t {construct_asset_file_code_name(file)}_size = sizeof(emb_{construct_asset_file_code_name(file)});\n"
        rawAssetsHeader += "\n"
        staticRawAssetsSource += "\n"
        rawAssetsSource += "\n"

    assetsHeader: str = string.Template(assetsHeaderTemplate).substitute(
        shaderAssetsHeader=shaderAssetsHeader,
        textureAssetsHeader=textureAssetsHeader,
        rawAssetsHeader=rawAssetsHeader
    )
    assetsSource: str = string.Template(assetsSourceTemplate).substitute(
        staticRawAssetsSource=staticRawAssetsSource,
        rawAssetsSource=rawAssetsSource
    )

    write_str(path.GENERATED_ASSETS_HEADER, assetsHeader)
    write_str(path.GENERATED_ASSETS_SOURCE, assetsSource)
    run_command(["clang-format", "-i", path.GENERATED_ASSETS_HEADER])
    run_command(["clang-format", "-i", path.GENERATED_ASSETS_SOURCE])

    return 0

if __name__ == "__main__":
    sys.exit(generate())

__all__ = [
    "asset_types",
    "asset_t",
    "construct_asset_file_path",
    "construct_asset_file_doc",
    "construct_asset_file_code_name",
    "construct_asset_doc",
    "generate"
]
