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
    MATERIAL: int = 0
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
                    ".vert": asset_types.MATERIAL,
                    ".frag": asset_types.MATERIAL,
                    ".png": asset_types.TEXTURE
            }
            if extension in extensionMap:
                assetMap[name].type = extensionMap[extension]
            else:
                assetMap[name].type = asset_types.UNKNOWN
    
    materialAssets: list[asset_t] = []
    textureAssets: list[asset_t] = []
    for value in assetMap.values():
        match value.type:
            case asset_types.MATERIAL:
                materialAssets.append(value)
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

#define WGK_ASSET_TO_INDEX(asset) static_cast<std::size_t>(asset)

#define WGK_MATERIAL_ASSET_COUNT static_cast<std::size_t>(wgk::asset::material::count)
#define WGK_TEXTURE_ASSET_COUNT static_cast<std::size_t>(wgk::asset::texture::count)

#define WGK_VALID_MATERIAL_ASSET(material) (WGK_ASSET_TO_INDEX(material) > WGK_ASSET_TO_INDEX(wgk::asset::material::unknown) && WGK_ASSET_TO_INDEX(material) < WGK_MATERIAL_ASSET_COUNT)
#define WGK_VALID_TEXTURE_ASSET(texture) (WGK_ASSET_TO_INDEX(texture) > WGK_ASSET_TO_INDEX(wgk::asset::texture::unknown) && WGK_ASSET_TO_INDEX(texture) < WGK_TEXTURE_ASSET_COUNT)

namespace wgk::asset {

enum class material {
\tunknown = -1,
$materialAssetsHeader
\tcount = $materialAssetsCount
};

enum class texture {
\tunknown = -1,
$textureAssetsHeader
\tcount = $textureAssetsCount
};

namespace raw {

$rawAssetsHeader

} /* namespace raw */

namespace payload {

$assetPayloadsHeader

} /* namespace payload */

} /* namespace wgk::asset */

#endif /* WGK_GENERATED_ASSETS_H */"""

    assetsSourceTemplate: str = """/* Copyright (c) 2026 Klumzy Duk Gamez
 * See LICENSE.md for terms. */

/* This is a generated file, do not edit! */

#include "wgk/generated/assets.h"

$staticRawAssetsSource

namespace wgk::asset {

namespace raw {

$rawAssetsSource

} /* namespace raw */

namespace payload {

$assetPayloadsSource

} /* namespace payload */

} /* namespace wgk::asset */
"""

    materialAssetsHeader: str = ""
    materialAssetsCount: str = f"{len(materialAssets)}"
    textureAssetsHeader: str = ""
    textureAssetsCount: str = f"{len(textureAssets)}"
    rawAssetsHeader: str = ""
    assetPayloadsHeader: str = ""

    staticRawAssetsSource: str = ""
    rawAssetsSource: str = ""
    assetPayloadsSource: str = ""

    assetPayloadsHeader += """struct material {
\tconst char* const* vert = nullptr;
\tconst char* const* frag = nullptr;
};
extern material g_materials[WGK_MATERIAL_ASSET_COUNT];\n\n"""
    assetPayloadsSource += "material g_materials[WGK_MATERIAL_ASSET_COUNT] = {\n"
    for i, material in enumerate(materialAssets):
        materialAssetsHeader += f"\t{material.name} = {i},"
        assetPayloadsSource += f"\t[WGK_ASSET_TO_INDEX(asset::material::{material.name})] = "
        assetPayloadsSource += "{\n"
        if len(material.files) > 2:
            log(color.RED, f"Too many material files attached to material asset \"{material.name}\": expected 2 got {len(material.files)}")
            continue
        if len(material.files) < 2:
            log(color.RED, f"Too little material files attached to material asset \"{material.name}\": expected 2 got {len(material.files)}")
            continue
        material.files = sorted(material.files, key=lambda f: (not f.endswith(".vert"), f))
        for j, file in enumerate(material.files):
            rawAssetsHeader += f"extern const char* const g_{construct_asset_file_code_name(file)};\n"
            staticRawAssetsSource += f"static const char emb_{construct_asset_file_code_name(file)}[] = "
            staticRawAssetsSource += "{\n#embed \""
            staticRawAssetsSource += construct_asset_file_path(file)
            staticRawAssetsSource += "\" suffix(, 0)\n};\n"
            rawAssetsSource += f"const char* const g_{construct_asset_file_code_name(file)} = emb_{construct_asset_file_code_name(file)};\n"
            assetPayloadsSource += f"\t\t&raw::g_{construct_asset_file_code_name(file)}"
            if j == len(material.files) - 1:
                assetPayloadsSource += "\n"
            else:
                assetPayloadsSource += ",\n"
        rawAssetsHeader += "\n"
        staticRawAssetsSource += "\n"
        rawAssetsSource += "\n"
        assetPayloadsSource += ""
        if i == len(materialAssets) - 1:
            assetPayloadsSource += "}\n"
        else:
            assetPayloadsSource += "},\n"
    assetPayloadsSource += "};\n\n"

    assetPayloadsHeader += """struct texture {
\tconst std::uint8_t* const* data = nullptr;
\tconst std::size_t* const size = nullptr;
};
extern texture g_textures[WGK_TEXTURE_ASSET_COUNT];\n\n"""
    assetPayloadsSource += "texture g_textures[WGK_TEXTURE_ASSET_COUNT] = {\n"
    for i, texture in enumerate(textureAssets):
        textureAssetsHeader += f"\t{texture.name} = {i},"
        assetPayloadsSource += f"\t[WGK_ASSET_TO_INDEX(asset::texture::{texture.name})] = "
        assetPayloadsSource += "{\n"
        if len(texture.files) > 1:
            log(color.RED, f"Too many png files attached to texture asset \"{texture.name}\": expected 1 got {len(texture.files)}")
            continue
        for file in texture.files:
            rawAssetsHeader += f"extern const std::uint8_t* const g_{construct_asset_file_code_name(file)};\n"
            rawAssetsHeader += f"extern const std::size_t g_{construct_asset_file_code_name(file)}_size;\n"
            staticRawAssetsSource += f"static const std::uint8_t emb_{construct_asset_file_code_name(file)}[] = "
            staticRawAssetsSource += "{\n#embed \""
            staticRawAssetsSource += construct_asset_file_path(file)
            staticRawAssetsSource += "\"\n};\n"
            rawAssetsSource += f"const std::uint8_t* const g_{construct_asset_file_code_name(file)} = emb_{construct_asset_file_code_name(file)};\n"
            rawAssetsSource += f"const std::size_t g_{construct_asset_file_code_name(file)}_size = sizeof(emb_{construct_asset_file_code_name(file)});\n"
            assetPayloadsSource += f"\t\t&raw::g_{construct_asset_file_code_name(file)},\n"
            assetPayloadsSource += f"\t\t&raw::g_{construct_asset_file_code_name(file)}_size\n"
        rawAssetsHeader += "\n"
        staticRawAssetsSource += "\n"
        rawAssetsSource += "\n"
        if i == len(materialAssets) - 1:
            assetPayloadsSource += "}\n"
        else:
            assetPayloadsSource += "},\n"
    assetPayloadsSource += "};\n"

    assetsHeader: str = string.Template(assetsHeaderTemplate).substitute(
        materialAssetsHeader=materialAssetsHeader,
        materialAssetsCount=materialAssetsCount,
        textureAssetsHeader=textureAssetsHeader,
        textureAssetsCount=textureAssetsCount,
        rawAssetsHeader=rawAssetsHeader,
        assetPayloadsHeader=assetPayloadsHeader
    )
    assetsSource: str = string.Template(assetsSourceTemplate).substitute(
        staticRawAssetsSource=staticRawAssetsSource,
        rawAssetsSource=rawAssetsSource,
        assetPayloadsSource=assetPayloadsSource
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
