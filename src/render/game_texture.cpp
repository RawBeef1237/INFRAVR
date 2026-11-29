// INFRA VR - INFRA's own textures from its game folder (see game_texture.h).
#include "game_texture.h"

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstring>

namespace ivr {
namespace gamefiles {
namespace {

std::string Lower(std::string s)
{
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return (char)std::tolower(c); });
    return s;
}

std::string Slashes(std::string s, char to)
{
    for (char &c : s)
        if (c == '/' || c == '\\')
            c = to;
    return s;
}

bool ReadWhole(const std::string &file, std::vector<uint8_t> &out)
{
    FILE *f = std::fopen(file.c_str(), "rb");
    if (!f)
        return false;
    std::fseek(f, 0, SEEK_END);
    long n = std::ftell(f);
    std::fseek(f, 0, SEEK_SET);
    bool ok = n >= 0;
    if (ok)
    {
        out.resize((size_t)n);
        ok = n == 0 || std::fread(out.data(), 1, (size_t)n, f) == (size_t)n;
    }
    std::fclose(f);
    return ok;
}

bool ReadRange(const std::string &file, uint32_t offset, uint32_t length, std::vector<uint8_t> &out)
{
    FILE *f = std::fopen(file.c_str(), "rb");
    if (!f)
        return false;
    size_t old = out.size();
    out.resize(old + length);
    bool ok = std::fseek(f, (long)offset, SEEK_SET) == 0 &&
              (length == 0 || std::fread(out.data() + old, 1, length, f) == length);
    std::fclose(f);
    return ok;
}

// Looks `path` (lower case, '/' separators) up in a VPK directory file ("..._dir.vpk").
bool ReadFromVpk(const std::string &dirFile, const std::string &path, std::vector<uint8_t> &out)
{
    std::vector<uint8_t> d;
    if (!ReadWhole(dirFile, d) || d.size() < 12)
        return false;
    uint32_t sig, ver, treeSize;
    std::memcpy(&sig, &d[0], 4);
    std::memcpy(&ver, &d[4], 4);
    std::memcpy(&treeSize, &d[8], 4);
    if (sig != 0x55AA1234u || (ver != 1 && ver != 2))
        return false;
    size_t header = ver == 2 ? 28 : 12;
    if (header + treeSize > d.size())
        return false;

    std::string wantDir, wantName, wantExt;
    size_t slash = path.rfind('/'), dot = path.rfind('.');
    if (dot == std::string::npos || (slash != std::string::npos && dot < slash))
        return false;
    wantDir = slash == std::string::npos ? " " : path.substr(0, slash);
    wantName = path.substr(slash == std::string::npos ? 0 : slash + 1, dot - (slash == std::string::npos ? 0 : slash + 1));
    wantExt = path.substr(dot + 1);

    size_t p = header, end = header + treeSize;
    auto str = [&](std::string &s) {
        size_t z = p;
        while (z < end && d[z])
            ++z;
        if (z >= end)
            return false;
        s.assign(reinterpret_cast<const char *>(&d[p]), z - p);
        p = z + 1;
        return true;
    };
    std::string ext, dir, name;
    while (str(ext) && !ext.empty())
    {
        bool extMatch = Lower(ext) == wantExt;
        while (str(dir) && !dir.empty())
        {
            bool dirMatch = extMatch && Lower(dir) == wantDir;
            while (str(name) && !name.empty())
            {
                if (p + 18 > end)
                    return false;
                uint16_t preload, archive;
                uint32_t offset, length;
                std::memcpy(&preload, &d[p + 4], 2);
                std::memcpy(&archive, &d[p + 6], 2);
                std::memcpy(&offset, &d[p + 8], 4);
                std::memcpy(&length, &d[p + 12], 4);
                p += 18;
                if (p + preload > end)
                    return false;
                if (dirMatch && Lower(name) == wantName)
                {
                    out.assign(d.begin() + p, d.begin() + p + preload);
                    if (length == 0)
                        return true;
                    if (archive == 0x7FFF)
                    {
                        size_t at = header + treeSize + offset;
                        if (at + length > d.size())
                            return false;
                        out.insert(out.end(), d.begin() + at, d.begin() + at + length);
                        return true;
                    }
                    char num[8];
                    std::snprintf(num, sizeof(num), "%03u", (unsigned)archive);
                    std::string base = dirFile.substr(0, dirFile.size() - 8); // strip "_dir.vpk"
                    return ReadRange(base + "_" + num + ".vpk", offset, length, out);
                }
                p += preload;
            }
        }
    }
    return false;
}

// --- VTF -------------------------------------------------------------------------------------------
enum VtfFormat
{
    F_RGBA8888 = 0, F_ABGR8888 = 1, F_RGB888 = 2, F_BGR888 = 3, F_ARGB8888 = 11, F_BGRA8888 = 12,
    F_DXT1 = 13, F_DXT3 = 14, F_DXT5 = 15, F_BGRX8888 = 16, F_DXT1A = 20
};

bool IsDxt(int f) { return f == F_DXT1 || f == F_DXT1A || f == F_DXT3 || f == F_DXT5; }

// Bytes of one image of this format and size; 0 = unsupported format.
size_t ImageSize(int f, int w, int h)
{
    w = std::max(1, w);
    h = std::max(1, h);
    switch (f)
    {
    case F_DXT1:
    case F_DXT1A:
        return (size_t)((w + 3) / 4) * ((h + 3) / 4) * 8;
    case F_DXT3:
    case F_DXT5:
        return (size_t)((w + 3) / 4) * ((h + 3) / 4) * 16;
    case F_RGBA8888:
    case F_ABGR8888:
    case F_ARGB8888:
    case F_BGRA8888:
    case F_BGRX8888:
        return (size_t)w * h * 4;
    case F_RGB888:
    case F_BGR888:
        return (size_t)w * h * 3;
    default:
        return 0;
    }
}

void Rgb565(uint16_t c, int out[3])
{
    out[0] = ((c >> 11) & 31) * 255 / 31;
    out[1] = ((c >> 5) & 63) * 255 / 63;
    out[2] = (c & 31) * 255 / 31;
}

void DecodeDxt(int f, const uint8_t *src, int w, int h, uint8_t *dst)
{
    size_t blockBytes = (f == F_DXT1 || f == F_DXT1A) ? 8 : 16;
    for (int by = 0; by < (h + 3) / 4; ++by)
        for (int bx = 0; bx < (w + 3) / 4; ++bx, src += blockBytes)
        {
            const uint8_t *cb = blockBytes == 16 ? src + 8 : src;
            uint8_t alpha[16];
            std::fill(alpha, alpha + 16, 255);
            if (f == F_DXT3)
                for (int i = 0; i < 16; ++i)
                    alpha[i] = (uint8_t)(((src[i / 2] >> ((i & 1) * 4)) & 15) * 17);
            else if (f == F_DXT5)
            {
                int a0 = src[0], a1 = src[1];
                int pal[8] = {a0, a1};
                if (a0 > a1)
                    for (int i = 1; i < 7; ++i)
                        pal[i + 1] = ((7 - i) * a0 + i * a1) / 7;
                else
                {
                    for (int i = 1; i < 5; ++i)
                        pal[i + 1] = ((5 - i) * a0 + i * a1) / 5;
                    pal[6] = 0;
                    pal[7] = 255;
                }
                uint64_t bits = 0;
                for (int i = 0; i < 6; ++i)
                    bits |= (uint64_t)src[2 + i] << (8 * i);
                for (int i = 0; i < 16; ++i)
                    alpha[i] = (uint8_t)pal[(bits >> (3 * i)) & 7];
            }
            uint16_t c0 = (uint16_t)(cb[0] | cb[1] << 8), c1 = (uint16_t)(cb[2] | cb[3] << 8);
            int col[4][4];
            Rgb565(c0, col[0]);
            Rgb565(c1, col[1]);
            col[0][3] = col[1][3] = col[2][3] = col[3][3] = 255;
            bool four = c0 > c1 || blockBytes == 16;
            for (int k = 0; k < 3; ++k)
            {
                if (four)
                {
                    col[2][k] = (2 * col[0][k] + col[1][k]) / 3;
                    col[3][k] = (col[0][k] + 2 * col[1][k]) / 3;
                }
                else
                {
                    col[2][k] = (col[0][k] + col[1][k]) / 2;
                    col[3][k] = 0;
                }
            }
            if (!four && f == F_DXT1A)
                col[3][3] = 0;
            uint32_t idx = (uint32_t)(cb[4] | cb[5] << 8 | cb[6] << 16 | (uint32_t)cb[7] << 24);
            for (int i = 0; i < 16; ++i)
            {
                int x = bx * 4 + (i & 3), y = by * 4 + (i >> 2);
                if (x >= w || y >= h)
                    continue;
                const int *c = col[(idx >> (2 * i)) & 3];
                uint8_t *o = dst + ((size_t)y * w + x) * 4;
                o[0] = (uint8_t)c[0];
                o[1] = (uint8_t)c[1];
                o[2] = (uint8_t)c[2];
                o[3] = (uint8_t)std::min(c[3], (int)alpha[i]);
            }
        }
}

void DecodeRaw(int f, const uint8_t *src, int w, int h, uint8_t *dst)
{
    size_t n = (size_t)w * h;
    for (size_t i = 0; i < n; ++i, dst += 4)
    {
        switch (f)
        {
        case F_RGBA8888: dst[0] = src[0], dst[1] = src[1], dst[2] = src[2], dst[3] = src[3], src += 4; break;
        case F_ABGR8888: dst[0] = src[3], dst[1] = src[2], dst[2] = src[1], dst[3] = src[0], src += 4; break;
        case F_ARGB8888: dst[0] = src[1], dst[1] = src[2], dst[2] = src[3], dst[3] = src[0], src += 4; break;
        case F_BGRA8888: dst[0] = src[2], dst[1] = src[1], dst[2] = src[0], dst[3] = src[3], src += 4; break;
        case F_BGRX8888: dst[0] = src[2], dst[1] = src[1], dst[2] = src[0], dst[3] = 255, src += 4; break;
        case F_RGB888: dst[0] = src[0], dst[1] = src[1], dst[2] = src[2], dst[3] = 255, src += 3; break;
        case F_BGR888: dst[0] = src[2], dst[1] = src[1], dst[2] = src[0], dst[3] = 255, src += 3; break;
        }
    }
}

} // namespace

bool ReadFile(const std::string &gameDir, const std::string &path, std::vector<uint8_t> &out)
{
    std::string rel = Lower(Slashes(path, '/'));
    while (!rel.empty() && rel[0] == '/')
        rel.erase(0, 1);
    if (ReadWhole(gameDir + Slashes(rel, '\\'), out))
        return true;
    for (const char *pak : {"pak01_dir.vpk", "pak02_dir.vpk"})
        if (ReadFromVpk(gameDir + pak, rel, out))
            return true;
    return false;
}

std::string VmtValue(const std::string &vmt, const std::string &key)
{
    std::string text = vmt, want = Lower(key);
    size_t p = 0;
    auto skipSpace = [&] {
        for (;;)
        {
            while (p < text.size() && std::isspace((unsigned char)text[p]))
                ++p;
            if (p + 1 < text.size() && text[p] == '/' && text[p + 1] == '/')
            {
                while (p < text.size() && text[p] != '\n')
                    ++p;
                continue;
            }
            return;
        }
    };
    auto token = [&](std::string &t) {
        skipSpace();
        if (p >= text.size())
            return false;
        t.clear();
        if (text[p] == '"')
        {
            size_t e = text.find('"', p + 1);
            if (e == std::string::npos)
                e = text.size();
            t = text.substr(p + 1, e - p - 1);
            p = e + 1;
        }
        else if (text[p] == '{' || text[p] == '}')
            t = text[p++];
        else
        {
            size_t s = p;
            while (p < text.size() && !std::isspace((unsigned char)text[p]) && text[p] != '"' && text[p] != '{' &&
                   text[p] != '}')
                ++p;
            t = text.substr(s, p - s);
        }
        return true;
    };
    std::string t, prev;
    bool prevIsKey = false;
    while (token(t))
    {
        if (t == "{" || t == "}")
        {
            prevIsKey = false;
            continue;
        }
        if (prevIsKey && Lower(prev) == want)
            return t;
        prev = t;
        prevIsKey = !prevIsKey;
    }
    return "";
}

bool DecodeVtf(const std::vector<uint8_t> &v, GlbImage &out, std::string *error)
{
    auto fail = [&](const char *why) {
        if (error)
            *error = why;
        return false;
    };
    if (v.size() < 64 || std::memcmp(v.data(), "VTF\0", 4) != 0)
        return fail("not a VTF file");
    uint32_t verMajor, verMinor, headerSize, flags;
    uint16_t w, h, frames;
    int32_t format, lowFormat;
    std::memcpy(&verMajor, &v[4], 4);
    std::memcpy(&verMinor, &v[8], 4);
    std::memcpy(&headerSize, &v[12], 4);
    std::memcpy(&w, &v[16], 2);
    std::memcpy(&h, &v[18], 2);
    std::memcpy(&flags, &v[20], 4);
    std::memcpy(&frames, &v[24], 2);
    std::memcpy(&format, &v[52], 4);
    int mips = v[56];
    std::memcpy(&lowFormat, &v[57], 4);
    int lowW = v[61], lowH = v[62];
    int depth = 1;
    if (verMajor != 7)
        return fail("unknown VTF version");
    if (verMinor >= 2 && v.size() >= 65)
    {
        uint16_t d16;
        std::memcpy(&d16, &v[63], 2);
        depth = std::max<int>(1, d16);
    }
    if (ImageSize(format, w, h) == 0)
        return fail("unsupported VTF image format");
    if (w == 0 || h == 0 || mips < 1)
        return fail("empty VTF image");
    frames = std::max<uint16_t>(1, frames);
    int faces = (flags & 0x4000) ? (verMinor < 5 ? 7 : 6) : 1; // TEXTUREFLAGS_ENVMAP

    size_t data = 0;
    if (verMinor >= 3)
    {
        uint32_t count;
        std::memcpy(&count, &v[68], 4);
        bool found = false;
        for (uint32_t i = 0; i < count && 80 + i * 8 + 8 <= v.size(); ++i)
        {
            const uint8_t *r = &v[80 + i * 8];
            if (r[0] == 0x30 && r[1] == 0 && r[2] == 0)
            {
                uint32_t off;
                std::memcpy(&off, r + 4, 4);
                data = off;
                found = true;
                break;
            }
        }
        if (!found)
            return fail("VTF has no high-resolution image");
    }
    else
    {
        size_t low = lowFormat >= 0 && lowW && lowH ? ImageSize(lowFormat, lowW, lowH) : 0;
        data = headerSize + low;
    }
    // Mips are stored smallest first; each holds frames x faces x slices images.
    for (int m = mips - 1; m >= 1; --m)
        data += ImageSize(format, w >> m, h >> m) * frames * faces * std::max(1, depth >> m);
    size_t size = ImageSize(format, w, h);
    if (data + size > v.size())
        return fail("VTF image data is cut short");
    out.width = w;
    out.height = h;
    out.rgba.assign((size_t)w * h * 4, 0);
    if (IsDxt(format))
        DecodeDxt(format, &v[data], w, h, out.rgba.data());
    else
        DecodeRaw(format, &v[data], w, h, out.rgba.data());
    return true;
}

bool LoadMaterialBaseTexture(const std::string &gameDir, const std::string &material, GlbImage &out,
                             std::string *texName, std::string *error, std::string *vmtText)
{
    auto fail = [&](const std::string &why) {
        if (error)
            *error = why;
        return false;
    };
    std::string mat = Lower(Slashes(material, '/'));
    if (mat.size() > 4 && mat.compare(mat.size() - 4, 4, ".vmt") == 0)
        mat.resize(mat.size() - 4);
    if (mat.compare(0, 10, "materials/") == 0)
        mat.erase(0, 10);
    std::vector<uint8_t> bytes;
    if (!ReadFile(gameDir, "materials/" + mat + ".vmt", bytes))
        return fail("materials/" + mat + ".vmt not found in INFRA's files");
    std::string text(bytes.begin(), bytes.end());
    if (vmtText)
        *vmtText = text;
    std::string tex = VmtValue(text, "$basetexture");
    if (tex.empty())
        return fail("materials/" + mat + ".vmt has no $baseTexture");
    tex = Lower(Slashes(tex, '/'));
    if (tex.size() > 4 && tex.compare(tex.size() - 4, 4, ".vtf") == 0)
        tex.resize(tex.size() - 4);
    if (texName)
        *texName = tex;
    if (!ReadFile(gameDir, "materials/" + tex + ".vtf", bytes))
        return fail("materials/" + tex + ".vtf not found in INFRA's files");
    std::string why;
    if (!DecodeVtf(bytes, out, &why))
        return fail("materials/" + tex + ".vtf: " + why);
    return true;
}

} // namespace gamefiles
} // namespace ivr
