// INFRA VR - INFRA's own textures for the mod's models: a material (.vmt) is looked up in INFRA's
// game folder (loose files first, then the pak01 / pak02 VPKs), its $baseTexture (.vtf) decoded to
// RGBA8. Plain file reading, no engine calls and no D3D, so it works at any time and in tests.
#pragma once
#include "glb_model.h"

#include <cstdint>
#include <string>
#include <vector>

namespace ivr {
namespace gamefiles {

// Reads `path` (relative to INFRA's game folder, e.g. "materials/models/x.vmt"; / or \) from
// `gameDir` (INFRA\infra\, trailing backslash): a loose file, else the first VPK that has it.
bool ReadFile(const std::string &gameDir, const std::string &path, std::vector<uint8_t> &out);

// The value of `key` (e.g. "$basetexture", case ignored) in a .vmt's text, or "".
std::string VmtValue(const std::string &vmt, const std::string &key);

// Decodes the largest mip level of a .vtf (first frame/face) to RGBA8, top row first.
// DXT1/3/5, BGRA8888, BGRX8888, RGBA8888, ABGR8888, ARGB8888, BGR888, RGB888.
bool DecodeVtf(const std::vector<uint8_t> &vtf, GlbImage &out, std::string *error = nullptr);

// Material name as INFRA writes it ("models/props_office/mobile_phone_001_skin1", with or
// without "materials/" and ".vmt") -> its base texture, decoded. `texName` gets the texture's name,
// `vmtText` the material's text (for its other keys, see VmtValue).
bool LoadMaterialBaseTexture(const std::string &gameDir, const std::string &material, GlbImage &out,
                             std::string *texName = nullptr, std::string *error = nullptr,
                             std::string *vmtText = nullptr);

} // namespace gamefiles
} // namespace ivr
