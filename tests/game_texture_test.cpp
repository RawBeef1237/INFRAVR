// Reads an INFRA material's base texture the way the phone scene does: the .vmt and the .vtf found
// in a game folder (loose files or pak01/pak02 VPKs), the largest mip decoded to RGBA8.
// Usage: game_texture_test <game folder with pak01_dir.vpk, trailing slash> <material> [out.rgba]
// Checks the material parsed, the size, and (for INFRA's phone) that the screen is self-illuminated
// in the alpha channel. Writes the pixels (RGBA8, top row first) to out.rgba for comparing.
#include "game_texture.h"

#include <cstdio>
#include <string>

using namespace ivr;

int main(int argc, char **argv)
{
    if (argc < 3)
    {
        std::printf("usage: game_texture_test <game folder> <material> [out.rgba]\n");
        return 2;
    }
    int fails = 0;
    auto check = [&](bool ok, const char *what) {
        std::printf("%s: %s\n", ok ? "ok  " : "FAIL", what);
        fails += !ok;
    };

    check(gamefiles::VmtValue("\"VertexLitGeneric\"\n{\n\t\"$baseTexture\" \"a/b\"\n// \"$selfillum\" 0\n$selfillum 1\n}",
                              "$basetexture") == "a/b",
          "vmt: quoted key, case ignored");
    check(gamefiles::VmtValue("VertexLitGeneric { // \"$selfillum\" \"0\"\n $selfillum 1 }", "$selfillum") == "1",
          "vmt: bare value, comment skipped");
    check(gamefiles::VmtValue("VertexLitGeneric { $phong 1 }", "$selfillum").empty(), "vmt: missing key");

    GlbImage img;
    std::string tex, why, vmt;
    bool loaded = gamefiles::LoadMaterialBaseTexture(argv[1], argv[2], img, &tex, &why, &vmt);
    std::printf("material %s -> texture %s, %dx%d%s%s\n", argv[2], tex.c_str(), img.width, img.height,
                loaded ? "" : ", error: ", why.c_str());
    check(loaded, "material and texture read and decoded");
    std::vector<uint8_t> bytes, none;
    check(gamefiles::ReadFile(argv[1], "MATERIALS\\models\\props_office\\mobile_phone_001_skin1.vmt", bytes),
          "path case and separators do not matter");
    check(!gamefiles::ReadFile(argv[1], "materials/no/such_file.vmt", none), "missing file not found");
    if (loaded)
    {
        check(img.width == 1024 && img.height == 1024 && img.rgba.size() == 1024u * 1024u * 4u, "1024x1024 RGBA");
        check(gamefiles::VmtValue(vmt, "$selfillum") == "1", "material is self-illuminated");
        // The phone's screen (left half of the texture) is the self-illumination mask; the back of
        // the phone (upper right) is not.
        auto alpha = [&](int x, int y) { return img.rgba[((size_t)y * img.width + x) * 4 + 3]; };
        check(alpha(260, 500) == 255, "screen alpha 255 (glows)");
        check(alpha(800, 100) < 64, "phone back alpha low (does not glow)");
        if (argc > 3)
        {
            FILE *f = std::fopen(argv[3], "wb");
            if (f)
            {
                std::fwrite(img.rgba.data(), 1, img.rgba.size(), f);
                std::fclose(f);
            }
        }
    }
    std::printf("%s\n", fails ? "FAILED" : "all passed");
    return fails ? 1 : 0;
}
