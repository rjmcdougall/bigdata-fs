/* ************************************************************************* *
 * Copyright 2008 VMware, Inc.  All rights reserved. -- VMware Confidential  *
 * ************************************************************************* */

/*
 * svga3d_surfacedefs.h --
 *
 *      Surface definitions and inlineable utilities for SVGA3d.
 */

#ifndef _SVGA3D_SURFACEDEFS_H_
#define _SVGA3D_SURFACEDEFS_H_

#define INCLUDE_ALLOW_USERLEVEL
#define INCLUDE_ALLOW_MODULE
#include "includeCheck.h"

#include "svga3d_reg.h"
#include "clamped.h"

typedef struct SVGA3dCopyBoxList SVGA3dCopyBoxList;
typedef struct SVGA3dSurfaceDesc SVGA3dSurfaceDesc;

typedef struct SVGA3dSysMemImage {
   const SVGA3dSurfaceDesc *desc;
   const SVGA3dSize *size;
   uint32 pitch;
   uint8* data;
} SVGA3dSysMemImage;


/*
 * This is an internal maximum on the number of bytes in a single
 * surface. It's mostly here to prevent integer overflow attacks- this
 * isn't enough to prevent a buggy or malicious guest from allocating
 * an unbounded amount of VMX memory.
 */

#define SVGA3D_SURFACE_MAX_BYTES (256UL * 1024UL * 1024UL)

/*
 * SVGA3dBlockDesc describes the active data channels in a block.
 *
 * There can be at-most four active channels in a block:
 *    1. Red, bump W, luminance and depth are stored in the first channel.
 *    2. Green, bump V and stencil are stored in the second channel.
 *    3. Blue and bump U are stored in the third channel.
 *    4. Alpha and bump Q are stored in the fourth channel.
 *
 * Block channels can be used to store compressed and buffer data:
 *    1. For compressed formats, only the data channel is used and its size
 *       is equal to that of a singular block in the compression scheme.
 *    2. For buffer formats, only the data channel is used and its size is
 *       exactly one byte in length.
 *    3. In each case the bit depth represent the size of a singular block.
 *
 * Note: Compressed and IEEE formats do not use the bitMask structure.
 */

typedef enum {
   SVGA3DBLOCKDESC_NONE       = 0,        /* No channels are active */
   SVGA3DBLOCKDESC_BLUE       = 1 << 0,   /* Block with red channel data */
   SVGA3DBLOCKDESC_U          = 1 << 0,   /* Block with bump U channel data */
   SVGA3DBLOCKDESC_UV_VIDEO   = 1 << 7,   /* Block with alternating video U and V */
   SVGA3DBLOCKDESC_GREEN      = 1 << 1,   /* Block with green channel data */
   SVGA3DBLOCKDESC_V          = 1 << 1,   /* Block with bump V channel data */
   SVGA3DBLOCKDESC_STENCIL    = 1 << 1,   /* Block with a stencil channel */
   SVGA3DBLOCKDESC_RED        = 1 << 2,   /* Block with blue channel data */
   SVGA3DBLOCKDESC_W          = 1 << 2,   /* Block with bump W channel data */
   SVGA3DBLOCKDESC_LUMINANCE  = 1 << 2,   /* Block with luminance channel data */
   SVGA3DBLOCKDESC_Y          = 1 << 2,   /* Block with video luminance data */
   SVGA3DBLOCKDESC_DEPTH      = 1 << 2,   /* Block with depth channel */
   SVGA3DBLOCKDESC_ALPHA      = 1 << 3,   /* Block with an alpha channel */
   SVGA3DBLOCKDESC_Q          = 1 << 3,   /* Block with bump Q channel data */
   SVGA3DBLOCKDESC_BUFFER     = 1 << 4,   /* Block stores 1 byte of data */
   SVGA3DBLOCKDESC_COMPRESSED = 1 << 5,   /* Block stores n bytes of data depending
                                             on the compression method used */
   SVGA3DBLOCKDESC_IEEE_FP    = 1 << 6,   /* Block stores data in an IEEE floating point
                                             representation in all channels */
   SVGA3DBLOCKDESC_PLANAR_YUV = 1 << 8,   /* Three separate blocks store data. */
   SVGA3DBLOCKDESC_U_VIDEO    = 1 << 9,   /* Block with U video data */
   SVGA3DBLOCKDESC_V_VIDEO    = 1 << 10,  /* Block with V video data */

   SVGA3DBLOCKDESC_RG         = SVGA3DBLOCKDESC_RED |
                                SVGA3DBLOCKDESC_GREEN,
   SVGA3DBLOCKDESC_RGB        = SVGA3DBLOCKDESC_RG |
                                SVGA3DBLOCKDESC_BLUE,
   SVGA3DBLOCKDESC_RGBA       = SVGA3DBLOCKDESC_RGB |
                                SVGA3DBLOCKDESC_ALPHA,
   SVGA3DBLOCKDESC_UV         = SVGA3DBLOCKDESC_U |
                                SVGA3DBLOCKDESC_V,
   SVGA3DBLOCKDESC_UVL        = SVGA3DBLOCKDESC_UV |
                                SVGA3DBLOCKDESC_LUMINANCE,
   SVGA3DBLOCKDESC_UVWA       = SVGA3DBLOCKDESC_UV |
                                SVGA3DBLOCKDESC_W |
                                SVGA3DBLOCKDESC_ALPHA,
   SVGA3DBLOCKDESC_UVWQ       = SVGA3DBLOCKDESC_U |
                                SVGA3DBLOCKDESC_V |
                                SVGA3DBLOCKDESC_W |
                                SVGA3DBLOCKDESC_Q,
   SVGA3DBLOCKDESC_LA         = SVGA3DBLOCKDESC_LUMINANCE |
                                SVGA3DBLOCKDESC_ALPHA,
   SVGA3DBLOCKDESC_R_FP       = SVGA3DBLOCKDESC_RED |
                                SVGA3DBLOCKDESC_IEEE_FP,
   SVGA3DBLOCKDESC_RG_FP      = SVGA3DBLOCKDESC_R_FP |
                                SVGA3DBLOCKDESC_GREEN,
   SVGA3DBLOCKDESC_RGBA_FP    = SVGA3DBLOCKDESC_RG_FP |
                                SVGA3DBLOCKDESC_BLUE |
                                SVGA3DBLOCKDESC_ALPHA,
   SVGA3DBLOCKDESC_DS         = SVGA3DBLOCKDESC_DEPTH |
                                SVGA3DBLOCKDESC_STENCIL,
   SVGA3DBLOCKDESC_YUV        = SVGA3DBLOCKDESC_UV_VIDEO |
                                SVGA3DBLOCKDESC_Y,
   SVGA3DBLOCKDESC_AYUV       = SVGA3DBLOCKDESC_ALPHA |
                                SVGA3DBLOCKDESC_Y |
                                SVGA3DBLOCKDESC_U_VIDEO |
                                SVGA3DBLOCKDESC_V_VIDEO,
} SVGA3dBlockDesc;

#define SVGA3D_CHANNEL_DEF(type) \
   struct {                      \
      union {                    \
         type blue;              \
         type u;                 \
         type uv_video;          \
         type u_video;           \
      };                         \
      union {                    \
         type green;             \
         type v;                 \
         type stencil;           \
         type v_video;           \
      };                         \
      union {                    \
         type red;               \
         type w;                 \
         type luminance;         \
         type y;                 \
         type depth;             \
         type data;              \
      };                         \
      union {                    \
         type alpha;             \
         type q;                 \
      };                         \
   }

/*
 * SVGA3dSurfaceDesc describes the actual pixel data.
 *
 * This structure provides the following information:
 *    1. Block description.
 *    2. Dimensions of a block in the surface.
 *    3. Size of block in bytes.
 *    4. Bit depth of the pixel data.
 *    5. Channel bit depths and masks (if applicable).
 */

struct SVGA3dSurfaceDesc {
   SVGA3dBlockDesc blockDesc;
   SVGA3dSize blockSize;
   uint32 bytesPerBlock;
   uint32 pitchBytesPerBlock;

   struct {
      uint32 total;
      SVGA3D_CHANNEL_DEF(uint8);
   } bitDepth;

   struct {
      SVGA3D_CHANNEL_DEF(uint8);
   } bitOffset;
};

#undef SVGA3D_CHANNEL_DEF

static const SVGA3dSurfaceDesc g_SVGA3dSurfaceDescs[] = {
   {SVGA3DBLOCKDESC_NONE,        {1, 1, 1},  0, 0, {0, {{0}, {0}, {0}, {0}}},
    {{{0}, {0}, {0}, {0}}}},     /* SVGA3D_FORMAT_INVALID */

   {SVGA3DBLOCKDESC_RGB,         {1, 1, 1},  4, 4, {24, {{8}, {8}, {8}, {0}}},
    {{{0}, {8}, {16}, {24}}}},   /* SVGA3D_X8R8G8B8 */

   {SVGA3DBLOCKDESC_RGBA,        {1, 1, 1},  4, 4, {32, {{8}, {8}, {8}, {8}}},
    {{{0}, {8}, {16}, {24}}}},   /* SVGA3D_A8R8G8B8 */

   {SVGA3DBLOCKDESC_RGB,         {1, 1, 1},  2, 2, {16, {{5}, {6}, {5}, {0}}},
    {{{0}, {5}, {11}, {0}}}},    /* SVGA3D_R5G6B5 */

   {SVGA3DBLOCKDESC_RGB,         {1, 1, 1},  2, 2, {15, {{5}, {5}, {5}, {0}}},
    {{{0}, {5}, {10}, {0}}}},    /* SVGA3D_X1R5G5B5 */

   {SVGA3DBLOCKDESC_RGBA,        {1, 1, 1},  2, 2, {16, {{5}, {5}, {5}, {1}}},
    {{{0}, {5}, {10}, {15}}}},   /* SVGA3D_A1R5G5B5 */

   {SVGA3DBLOCKDESC_RGBA,        {1, 1, 1},  2, 2, {16, {{4}, {4}, {4}, {4}}},
    {{{0}, {4}, {8}, {12}}}},    /* SVGA3D_A4R4G4B4 */

   {SVGA3DBLOCKDESC_DEPTH,       {1, 1, 1},  4, 4, {32, {{0}, {0}, {32}, {0}}},
    {{{0}, {0}, {0}, {0}}}},     /* SVGA3D_Z_D32 */

   {SVGA3DBLOCKDESC_DEPTH,       {1, 1, 1},  2, 2, {16, {{0}, {0}, {16}, {0}}},
    {{{0}, {0}, {0}, {0}}}},     /* SVGA3D_Z_D16 */

   {SVGA3DBLOCKDESC_DS,          {1, 1, 1},  4, 4, {32, {{0}, {8}, {24}, {0}}},
    {{{0}, {24}, {0}, {0}}}},    /* SVGA3D_Z_D24S8 */

   {SVGA3DBLOCKDESC_DS,          {1, 1, 1},  2, 2, {16, {{0}, {1}, {15}, {0}}},
    {{{0}, {15}, {0}, {0}}}},    /* SVGA3D_Z_D15S1 */

   {SVGA3DBLOCKDESC_LUMINANCE,   {1, 1, 1},  1, 1, {8, {{0}, {0}, {8}, {0}}},
    {{{0}, {0}, {0}, {0}}}},     /* SVGA3D_LUMINANCE8 */

   {SVGA3DBLOCKDESC_LA,          {1, 1, 1},  1, 1, {8, {{0}, {0}, {4}, {4}}},
    {{{0}, {0}, {0}, {4}}}},     /* SVGA3D_LUMINANCE4_ALPHA4 */

   {SVGA3DBLOCKDESC_LUMINANCE,   {1, 1, 1},  2, 2, {16, {{0}, {0}, {16}, {0}}},
    {{{0}, {0}, {0}, {0}}}},     /* SVGA3D_LUMINANCE16 */

   {SVGA3DBLOCKDESC_LA,          {1, 1, 1},  2, 2, {16, {{0}, {0}, {8}, {8}}},
    {{{0}, {0}, {0}, {8}}}},     /* SVGA3D_LUMINANCE8_ALPHA8 */

   {SVGA3DBLOCKDESC_COMPRESSED,  {4, 4, 1},  8, 8, {64, {{0}, {0}, {64}, {0}}},
    {{{0}, {0}, {0}, {0}}}},     /* SVGA3D_DXT1 */

   {SVGA3DBLOCKDESC_COMPRESSED,  {4, 4, 1},  16, 16, {128, {{0}, {0}, {128}, {0}}},
    {{{0}, {0}, {0}, {0}}}},     /* SVGA3D_DXT2 */

   {SVGA3DBLOCKDESC_COMPRESSED,  {4, 4, 1},  16, 16, {128, {{0}, {0}, {128}, {0}}},
    {{{0}, {0}, {0}, {0}}}},     /* SVGA3D_DXT3 */

   {SVGA3DBLOCKDESC_COMPRESSED,  {4, 4, 1},  16, 16, {128, {{0}, {0}, {128}, {0}}},
    {{{0}, {0}, {0}, {0}}}},     /* SVGA3D_DXT4 */

   {SVGA3DBLOCKDESC_COMPRESSED,  {4, 4, 1},  16, 16, {128, {{0}, {0}, {128}, {0}}},
    {{{0}, {0}, {0}, {0}}}},     /* SVGA3D_DXT5 */

   {SVGA3DBLOCKDESC_UV,          {1, 1, 1},  2, 2, {16, {{0}, {0}, {8}, {8}}},
    {{{0}, {0}, {0}, {8}}}},     /* SVGA3D_BUMPU8V8 */

   {SVGA3DBLOCKDESC_UVL,         {1, 1, 1},  2, 2, {16, {{5}, {5}, {6}, {0}}},
    {{{11}, {6}, {0}, {0}}}},    /* SVGA3D_BUMPL6V5U5 */

   {SVGA3DBLOCKDESC_UVL,         {1, 1, 1},  4, 4, {32, {{8}, {8}, {8}, {0}}},
    {{{16}, {8}, {0}, {0}}}},    /* SVGA3D_BUMPX8L8V8U8 */

   {SVGA3DBLOCKDESC_UVL,         {1, 1, 1},  3, 3, {24, {{8}, {8}, {8}, {0}}},
    {{{16}, {8}, {0}, {0}}}},    /* SVGA3D_BUMPL8V8U8 */

   {SVGA3DBLOCKDESC_RGBA_FP,     {1, 1, 1},  8, 8, {64, {{16}, {16}, {16}, {16}}},
    {{{32}, {16}, {0}, {48}}}},  /* SVGA3D_ARGB_S10E5 */

   {SVGA3DBLOCKDESC_RGBA_FP,     {1, 1, 1},  16, 16, {128, {{32}, {32}, {32}, {32}}},
    {{{64}, {32}, {0}, {96}}}},  /* SVGA3D_ARGB_S23E8 */

   {SVGA3DBLOCKDESC_RGBA,        {1, 1, 1},  4, 4, {32, {{10}, {10}, {10}, {2}}},
    {{{0}, {10}, {20}, {30}}}},  /* SVGA3D_A2R10G10B10 */

   {SVGA3DBLOCKDESC_UV,          {1, 1, 1},  2, 2, {16, {{8}, {8}, {0}, {0}}},
    {{{8}, {0}, {0}, {0}}}},     /* SVGA3D_V8U8 */

   {SVGA3DBLOCKDESC_UVWQ,        {1, 1, 1},  4, 4, {32, {{8}, {8}, {8}, {8}}},
    {{{24}, {16}, {8}, {0}}}},   /* SVGA3D_Q8W8V8U8 */

   {SVGA3DBLOCKDESC_UV,          {1, 1, 1},  2, 2, {16, {{8}, {8}, {0}, {0}}},
    {{{8}, {0}, {0}, {0}}}},     /* SVGA3D_CxV8U8 */

   {SVGA3DBLOCKDESC_UVL,         {1, 1, 1},  4, 4, {24, {{8}, {8}, {8}, {0}}},
    {{{16}, {8}, {0}, {0}}}},    /* SVGA3D_X8L8V8U8 */

   {SVGA3DBLOCKDESC_UVWA,        {1, 1, 1},  4, 4, {32, {{10}, {10}, {10}, {2}}},
    {{{0}, {10}, {20}, {30}}}},  /* SVGA3D_A2W10V10U10 */

   {SVGA3DBLOCKDESC_ALPHA,       {1, 1, 1},  1, 1, {8, {{0}, {0}, {0}, {8}}},
    {{{0}, {0}, {0}, {0}}}},     /* SVGA3D_ALPHA8 */

   {SVGA3DBLOCKDESC_R_FP,        {1, 1, 1},  2, 2, {16, {{0}, {0}, {16}, {0}}},
    {{{0}, {0}, {0}, {0}}}},     /* SVGA3D_R_S10E5 */

   {SVGA3DBLOCKDESC_R_FP,        {1, 1, 1},  4, 4, {32, {{0}, {0}, {32}, {0}}},
    {{{0}, {0}, {0}, {0}}}},     /* SVGA3D_R_S23E8 */

   {SVGA3DBLOCKDESC_RG_FP,       {1, 1, 1},  4, 4, {32, {{0}, {16}, {16}, {0}}},
    {{{0}, {16}, {0}, {0}}}},    /* SVGA3D_RG_S10E5 */

   {SVGA3DBLOCKDESC_RG_FP,       {1, 1, 1},  8, 8, {64, {{0}, {32}, {32}, {0}}},
    {{{0}, {32}, {0}, {0}}}},    /* SVGA3D_RG_S23E8 */

   {SVGA3DBLOCKDESC_BUFFER,      {1, 1, 1},  1, 1, {8, {{0}, {0}, {8}, {0}}},
    {{{0}, {0}, {0}, {0}}}},     /* SVGA3D_BUFFER */

   {SVGA3DBLOCKDESC_DEPTH,       {1, 1, 1},  4, 4, {32, {{0}, {0}, {24}, {0}}},
    {{{0}, {24}, {0}, {0}}}},    /* SVGA3D_Z_D24X8 */

   {SVGA3DBLOCKDESC_UV,          {1, 1, 1},  4, 4, {32, {{16}, {16}, {0}, {0}}},
    {{{16}, {0}, {0}, {0}}}},    /* SVGA3D_V16U16 */

   {SVGA3DBLOCKDESC_RG,          {1, 1, 1},  4, 4, {32, {{0}, {16}, {16}, {0}}},
    {{{0}, {0}, {16}, {0}}}},    /* SVGA3D_G16R16 */

   {SVGA3DBLOCKDESC_RGBA,        {1, 1, 1},  8, 8, {64, {{16}, {16}, {16}, {16}}},
    {{{32}, {16}, {0}, {48}}}},  /* SVGA3D_A16B16G16R16 */

   {SVGA3DBLOCKDESC_YUV,         {1, 1, 1},  2, 2, {16, {{8}, {0}, {8}, {0}}},
    {{{0}, {0}, {8}, {0}}}},     /* SVGA3D_UYVY */

   {SVGA3DBLOCKDESC_YUV,         {1, 1, 1},  2, 2, {16, {{8}, {0}, {8}, {0}}},
    {{{8}, {0}, {0}, {0}}}},     /* SVGA3D_YUY2 */

   {SVGA3DBLOCKDESC_PLANAR_YUV,  {2, 2, 1},  6, 2, {48, {{0}, {0}, {48}, {0}}},
    {{{0}, {0}, {0}, {0}}}},     /* SVGA3D_NV12 */

   {SVGA3DBLOCKDESC_AYUV,        {1, 1, 1},  4, 4, {32, {{8}, {8}, {8}, {8}}},
    {{{0}, {8}, {16}, {24}}}},   /* SVGA3D_AYUV */
};

static const SVGA3dSurfaceDesc g_SVGA3dBppDesc32 =
{SVGA3DBLOCKDESC_RGB,         {1, 1, 1},  4, 4, {24, {{8}, {8}, {8}, {0}}},
 {{{0}, {8}, {16}, {0}}}};

static const SVGA3dSurfaceDesc g_SVGA3dBppDesc24 =
{SVGA3DBLOCKDESC_RGB,         {1, 1, 1},  3, 3, {24, {{8}, {8}, {8}, {0}}},
 {{{0}, {8}, {16}, {0}}}};

static const SVGA3dSurfaceDesc g_SVGA3dBppDesc16 =
{SVGA3DBLOCKDESC_RGB,         {1, 1, 1},  2, 2, {16, {{5}, {6}, {5}, {0}}},
 {{{0}, {5}, {11}, {0}}}};

static const SVGA3dSurfaceDesc g_SVGA3dBppDesc15 =
{SVGA3DBLOCKDESC_RGB,         {1, 1, 1},  2, 2, {15, {{5}, {5}, {5}, {0}}},
 {{{0}, {5}, {10}, {0}}}};

static const SVGA3dSurfaceDesc g_SVGA3dBppDesc8 =
{SVGA3DBLOCKDESC_RGB,         {1, 1, 1},  1, 1, {8, {{3}, {3}, {2}, {0}}},
 {{{0}, {3}, {6}, {0}}}};

static const SVGA3dSurfaceDesc g_SVGA3dBppDesc6 =
{SVGA3DBLOCKDESC_RGB,         {1, 1, 1},  1, 1, {6, {{2}, {2}, {2}, {0}}},
 {{{0}, {2}, {4}, {0}}}};

static const SVGA3dSurfaceDesc g_SVGA3dBppDesc3 =
{SVGA3DBLOCKDESC_RGB,         {1, 1, 1},  1, 1, {3, {{1}, {1}, {1}, {0}}},
 {{{0}, {1}, {2}, {0}}}};

/*
 * Texture formats and per-format capabilities, for D3D8 and D3D9
 * runtimes. At this point, most of the capabilities in this table are
 * correct. Any exceptions (capabilities we're lying about) should be
 * commented here!
 *
 * SVGA3DFORMAT_OP_SRGBREAD --
 * SVGA3DFORMAT_OP_SRGBWRITE --
 *
 *    Gamma correction, required by modern DX9 games like Half Life 2.
 *    We support gamma correction only when using pixel shaders. Gamma
 *    correction is ignored when using the fixed-function pixel pipeline.
 *    This shouldn't matter much for real apps, but it will cause some
 *    DCT breakages until we have FFP->Shader.
 */
#define SVGA3D_FORMAT_USAGE(fourCC, ops) {SVGA3D_ ## fourCC, ops, SVGA3D_DEVCAP_SURFACEFMT_ ## fourCC }

typedef struct {
   SVGA3dSurfaceFormat format;
   uint32 operations;
   SVGA3dDevCapIndex cap;
} SVGA3dFormatUsage;

static const SVGA3dFormatUsage g_SVGA3dDefaultFormatUsageTable[] = {
    /*
     * 32-bit color formats
     */

    SVGA3D_FORMAT_USAGE(X8R8G8B8,      SVGA3DFORMAT_OP_TEXTURE |
                                       SVGA3DFORMAT_OP_CUBETEXTURE |
                                       SVGA3DFORMAT_OP_VOLUMETEXTURE |
                                       SVGA3DFORMAT_OP_DISPLAYMODE |
                                       SVGA3DFORMAT_OP_3DACCELERATION |
                                       SVGA3DFORMAT_OP_CONVERT_TO_ARGB |
                                       SVGA3DFORMAT_OP_MEMBEROFGROUP_ARGB |
                                       SVGA3DFORMAT_OP_OFFSCREENPLAIN |
                                       SVGA3DFORMAT_OP_SRGBREAD |
                                       SVGA3DFORMAT_OP_SRGBWRITE |
                                       SVGA3DFORMAT_OP_SAME_FORMAT_RENDERTARGET |
                                       SVGA3DFORMAT_OP_OFFSCREEN_RENDERTARGET),

    SVGA3D_FORMAT_USAGE(A8R8G8B8,      SVGA3DFORMAT_OP_TEXTURE |
                                       SVGA3DFORMAT_OP_CUBETEXTURE |
                                       SVGA3DFORMAT_OP_VOLUMETEXTURE |
                                       SVGA3DFORMAT_OP_CONVERT_TO_ARGB |
                                       SVGA3DFORMAT_OP_MEMBEROFGROUP_ARGB |
                                       SVGA3DFORMAT_OP_OFFSCREENPLAIN |
                                       SVGA3DFORMAT_OP_SRGBREAD |
                                       SVGA3DFORMAT_OP_SRGBWRITE |
                                       SVGA3DFORMAT_OP_SAME_FORMAT_RENDERTARGET |
                                       SVGA3DFORMAT_OP_SAME_FORMAT_UP_TO_ALPHA_RENDERTARGET |
                                       SVGA3DFORMAT_OP_OFFSCREEN_RENDERTARGET),

    SVGA3D_FORMAT_USAGE(A2R10G10B10,   SVGA3DFORMAT_OP_TEXTURE |
                                       SVGA3DFORMAT_OP_CUBETEXTURE |
                                       SVGA3DFORMAT_OP_VOLUMETEXTURE |
                                       SVGA3DFORMAT_OP_CONVERT_TO_ARGB |
                                       SVGA3DFORMAT_OP_MEMBEROFGROUP_ARGB |
                                       SVGA3DFORMAT_OP_OFFSCREENPLAIN |
                                       SVGA3DFORMAT_OP_SRGBREAD |
                                       SVGA3DFORMAT_OP_SRGBWRITE |
                                       SVGA3DFORMAT_OP_SAME_FORMAT_RENDERTARGET |
                                       SVGA3DFORMAT_OP_OFFSCREEN_RENDERTARGET),

    /*
     * 16-bit color formats
     */

    SVGA3D_FORMAT_USAGE(X1R5G5B5,      SVGA3DFORMAT_OP_TEXTURE |
                                       SVGA3DFORMAT_OP_CUBETEXTURE |
                                       SVGA3DFORMAT_OP_VOLUMETEXTURE |
                                       SVGA3DFORMAT_OP_CONVERT_TO_ARGB |
                                       SVGA3DFORMAT_OP_MEMBEROFGROUP_ARGB |
                                       SVGA3DFORMAT_OP_OFFSCREENPLAIN |
                                       SVGA3DFORMAT_OP_SRGBREAD |
                                       SVGA3DFORMAT_OP_SRGBWRITE |
                                       SVGA3DFORMAT_OP_SAME_FORMAT_RENDERTARGET |
                                       SVGA3DFORMAT_OP_OFFSCREEN_RENDERTARGET),

    SVGA3D_FORMAT_USAGE(A1R5G5B5,      SVGA3DFORMAT_OP_TEXTURE |
                                       SVGA3DFORMAT_OP_CUBETEXTURE |
                                       SVGA3DFORMAT_OP_VOLUMETEXTURE |
                                       SVGA3DFORMAT_OP_CONVERT_TO_ARGB |
                                       SVGA3DFORMAT_OP_MEMBEROFGROUP_ARGB |
                                       SVGA3DFORMAT_OP_OFFSCREENPLAIN |
                                       SVGA3DFORMAT_OP_SRGBREAD |
                                       SVGA3DFORMAT_OP_SRGBWRITE |
                                       SVGA3DFORMAT_OP_SAME_FORMAT_RENDERTARGET |
                                       SVGA3DFORMAT_OP_SAME_FORMAT_UP_TO_ALPHA_RENDERTARGET |
                                       SVGA3DFORMAT_OP_OFFSCREEN_RENDERTARGET),

    SVGA3D_FORMAT_USAGE(A4R4G4B4,      SVGA3DFORMAT_OP_TEXTURE |
                                       SVGA3DFORMAT_OP_CUBETEXTURE |
                                       SVGA3DFORMAT_OP_VOLUMETEXTURE |
                                       SVGA3DFORMAT_OP_OFFSCREENPLAIN |
                                       SVGA3DFORMAT_OP_SRGBREAD |
                                       SVGA3DFORMAT_OP_SRGBWRITE |
                                       SVGA3DFORMAT_OP_SAME_FORMAT_RENDERTARGET |
                                       SVGA3DFORMAT_OP_SAME_FORMAT_UP_TO_ALPHA_RENDERTARGET |
                                       SVGA3DFORMAT_OP_OFFSCREEN_RENDERTARGET),

    SVGA3D_FORMAT_USAGE(R5G6B5,        SVGA3DFORMAT_OP_TEXTURE |
                                       SVGA3DFORMAT_OP_CUBETEXTURE |
                                       SVGA3DFORMAT_OP_VOLUMETEXTURE |
                                       SVGA3DFORMAT_OP_DISPLAYMODE |
                                       SVGA3DFORMAT_OP_3DACCELERATION |
                                       SVGA3DFORMAT_OP_CONVERT_TO_ARGB |
                                       SVGA3DFORMAT_OP_MEMBEROFGROUP_ARGB |
                                       SVGA3DFORMAT_OP_OFFSCREENPLAIN |
                                       SVGA3DFORMAT_OP_SRGBREAD |
                                       SVGA3DFORMAT_OP_SRGBWRITE |
                                       SVGA3DFORMAT_OP_SAME_FORMAT_RENDERTARGET |
                                       SVGA3DFORMAT_OP_OFFSCREEN_RENDERTARGET),

    /*
     * Luminance/alpha formats.
     */

    SVGA3D_FORMAT_USAGE(LUMINANCE16,         SVGA3DFORMAT_OP_TEXTURE |
                                             SVGA3DFORMAT_OP_CUBETEXTURE |
                                             SVGA3DFORMAT_OP_VOLUMETEXTURE |
                                             SVGA3DFORMAT_OP_OFFSCREENPLAIN),

    SVGA3D_FORMAT_USAGE(LUMINANCE8_ALPHA8,   SVGA3DFORMAT_OP_TEXTURE |
                                             SVGA3DFORMAT_OP_CUBETEXTURE |
                                             SVGA3DFORMAT_OP_VOLUMETEXTURE |
                                             SVGA3DFORMAT_OP_OFFSCREENPLAIN),

    SVGA3D_FORMAT_USAGE(ALPHA8,              SVGA3DFORMAT_OP_TEXTURE |
                                             SVGA3DFORMAT_OP_CUBETEXTURE |
                                             SVGA3DFORMAT_OP_VOLUMETEXTURE |
                                             SVGA3DFORMAT_OP_OFFSCREENPLAIN),

    SVGA3D_FORMAT_USAGE(LUMINANCE8,          SVGA3DFORMAT_OP_TEXTURE |
                                             SVGA3DFORMAT_OP_CUBETEXTURE |
                                             SVGA3DFORMAT_OP_VOLUMETEXTURE |
                                             SVGA3DFORMAT_OP_OFFSCREENPLAIN),

    /*
     * Depth and stencil formats.
     *
     * The supported formats are D16 and D24S8. Stenciling with 16 bit depth is
     * not supported by current hardware.
     */

    SVGA3D_FORMAT_USAGE(Z_D16,            SVGA3DFORMAT_OP_ZSTENCIL |
                                          SVGA3DFORMAT_OP_ZSTENCIL_WITH_ARBITRARY_COLOR_DEPTH),
    SVGA3D_FORMAT_USAGE(Z_D24S8,          SVGA3DFORMAT_OP_ZSTENCIL |
                                          SVGA3DFORMAT_OP_ZSTENCIL_WITH_ARBITRARY_COLOR_DEPTH),
    SVGA3D_FORMAT_USAGE(Z_D24X8,          SVGA3DFORMAT_OP_ZSTENCIL |
                                          SVGA3DFORMAT_OP_ZSTENCIL_WITH_ARBITRARY_COLOR_DEPTH),

    /*
     * Compressed texture formats.
     *
     * XXX: At the moment, we don't support compressed volume textures. Most of the
     *      infrastructure is in place, and some things will appear to work if you
     *      just add the SVGA3DFORMAT_OP_VOLUMETEXTURE flags below, but D3D and OpenGL
     *      use slightly different encodings for compressed volume textures. D3D uses
     *      4x4x1 blocks, while OpenGL uses 4x4x1, 4x4x2, or 4x4x4 blocks depending
     *      on the texture dimensions. See the NV_texture_compression_vtc extension.
     */

    SVGA3D_FORMAT_USAGE(DXT1,          SVGA3DFORMAT_OP_TEXTURE |
                                       SVGA3DFORMAT_OP_SRGBREAD |
                                       SVGA3DFORMAT_OP_CUBETEXTURE |
                                       SVGA3DFORMAT_OP_OFFSCREENPLAIN),

    SVGA3D_FORMAT_USAGE(DXT2,          SVGA3DFORMAT_OP_TEXTURE |
                                       SVGA3DFORMAT_OP_SRGBREAD |
                                       SVGA3DFORMAT_OP_CUBETEXTURE |
                                       SVGA3DFORMAT_OP_OFFSCREENPLAIN),

    SVGA3D_FORMAT_USAGE(DXT3,          SVGA3DFORMAT_OP_TEXTURE |
                                       SVGA3DFORMAT_OP_SRGBREAD |
                                       SVGA3DFORMAT_OP_CUBETEXTURE |
                                       SVGA3DFORMAT_OP_OFFSCREENPLAIN),

    SVGA3D_FORMAT_USAGE(DXT4,          SVGA3DFORMAT_OP_TEXTURE |
                                       SVGA3DFORMAT_OP_SRGBREAD |
                                       SVGA3DFORMAT_OP_CUBETEXTURE |
                                       SVGA3DFORMAT_OP_OFFSCREENPLAIN),

    SVGA3D_FORMAT_USAGE(DXT5,          SVGA3DFORMAT_OP_TEXTURE |
                                       SVGA3DFORMAT_OP_SRGBREAD |
                                       SVGA3DFORMAT_OP_CUBETEXTURE |
                                       SVGA3DFORMAT_OP_OFFSCREENPLAIN),

    /*
     * Signed textures. These can be used for fixed-function bump
     * mapping (which we don't support well) using the
     * SVGA3DFORMAT_OP_BUMPMAP flag, or for generic use in shaders. These
     * texture formats are commonly used in modern games as normal
     * maps, for example.
     *
     * NB: These can generally have the same flags as regular unsigned
     *     textures, since we emulate them with unsigned textures
     *     on the host. Also note that some games (Half Life 2) will crash
     *     if we claim to support signed textures but not signed cubemaps.
     */

    SVGA3D_FORMAT_USAGE(BUMPX8L8V8U8,  SVGA3DFORMAT_OP_TEXTURE |
                                       SVGA3DFORMAT_OP_CUBETEXTURE |
                                       SVGA3DFORMAT_OP_BUMPMAP |
                                       SVGA3DFORMAT_OP_OFFSCREENPLAIN),

    SVGA3D_FORMAT_USAGE(A2W10V10U10,   SVGA3DFORMAT_OP_TEXTURE |
                                       SVGA3DFORMAT_OP_BUMPMAP |
                                       SVGA3DFORMAT_OP_OFFSCREENPLAIN),

    SVGA3D_FORMAT_USAGE(BUMPU8V8,      SVGA3DFORMAT_OP_TEXTURE |
                                       SVGA3DFORMAT_OP_CUBETEXTURE |
                                       SVGA3DFORMAT_OP_VOLUMETEXTURE |
                                       SVGA3DFORMAT_OP_BUMPMAP |
                                       SVGA3DFORMAT_OP_OFFSCREENPLAIN),

    SVGA3D_FORMAT_USAGE(Q8W8V8U8,      SVGA3DFORMAT_OP_TEXTURE |
                                       SVGA3DFORMAT_OP_CUBETEXTURE |
                                       SVGA3DFORMAT_OP_BUMPMAP |
                                       SVGA3DFORMAT_OP_OFFSCREENPLAIN),

    SVGA3D_FORMAT_USAGE(CxV8U8,        SVGA3DFORMAT_OP_TEXTURE |
                                       SVGA3DFORMAT_OP_BUMPMAP |
                                       SVGA3DFORMAT_OP_OFFSCREENPLAIN),

    /*
     * Floating-point color formats
     */

    SVGA3D_FORMAT_USAGE(R_S10E5,       SVGA3DFORMAT_OP_TEXTURE |
                                       SVGA3DFORMAT_OP_VOLUMETEXTURE |
                                       SVGA3DFORMAT_OP_CUBETEXTURE |
                                       SVGA3DFORMAT_OP_OFFSCREENPLAIN |
                                       SVGA3DFORMAT_OP_SRGBREAD |
                                       SVGA3DFORMAT_OP_SRGBWRITE |
                                       SVGA3DFORMAT_OP_SAME_FORMAT_RENDERTARGET |
                                       SVGA3DFORMAT_OP_OFFSCREEN_RENDERTARGET),

    SVGA3D_FORMAT_USAGE(R_S23E8,       SVGA3DFORMAT_OP_TEXTURE |
                                       SVGA3DFORMAT_OP_VOLUMETEXTURE |
                                       SVGA3DFORMAT_OP_CUBETEXTURE |
                                       SVGA3DFORMAT_OP_OFFSCREENPLAIN |
                                       SVGA3DFORMAT_OP_SRGBREAD |
                                       SVGA3DFORMAT_OP_SRGBWRITE |
                                       SVGA3DFORMAT_OP_SAME_FORMAT_RENDERTARGET |
                                       SVGA3DFORMAT_OP_OFFSCREEN_RENDERTARGET),

    SVGA3D_FORMAT_USAGE(RG_S10E5,      SVGA3DFORMAT_OP_TEXTURE |
                                       SVGA3DFORMAT_OP_VOLUMETEXTURE |
                                       SVGA3DFORMAT_OP_CUBETEXTURE |
                                       SVGA3DFORMAT_OP_OFFSCREENPLAIN |
                                       SVGA3DFORMAT_OP_SRGBREAD |
                                       SVGA3DFORMAT_OP_SRGBWRITE |
                                       SVGA3DFORMAT_OP_SAME_FORMAT_RENDERTARGET |
                                       SVGA3DFORMAT_OP_OFFSCREEN_RENDERTARGET),

    SVGA3D_FORMAT_USAGE(RG_S23E8,      SVGA3DFORMAT_OP_TEXTURE |
                                       SVGA3DFORMAT_OP_VOLUMETEXTURE |
                                       SVGA3DFORMAT_OP_CUBETEXTURE |
                                       SVGA3DFORMAT_OP_OFFSCREENPLAIN |
                                       SVGA3DFORMAT_OP_SRGBREAD |
                                       SVGA3DFORMAT_OP_SRGBWRITE |
                                       SVGA3DFORMAT_OP_SAME_FORMAT_RENDERTARGET |
                                       SVGA3DFORMAT_OP_OFFSCREEN_RENDERTARGET),

    SVGA3D_FORMAT_USAGE(ARGB_S10E5,    SVGA3DFORMAT_OP_TEXTURE |
                                       SVGA3DFORMAT_OP_CUBETEXTURE |
                                       SVGA3DFORMAT_OP_VOLUMETEXTURE |
                                       SVGA3DFORMAT_OP_OFFSCREENPLAIN |
                                       SVGA3DFORMAT_OP_SRGBREAD |
                                       SVGA3DFORMAT_OP_SRGBWRITE |
                                       SVGA3DFORMAT_OP_SAME_FORMAT_RENDERTARGET |
                                       SVGA3DFORMAT_OP_OFFSCREEN_RENDERTARGET),

    SVGA3D_FORMAT_USAGE(ARGB_S23E8,    SVGA3DFORMAT_OP_TEXTURE |
                                       SVGA3DFORMAT_OP_CUBETEXTURE |
                                       SVGA3DFORMAT_OP_VOLUMETEXTURE |
                                       SVGA3DFORMAT_OP_OFFSCREENPLAIN |
                                       SVGA3DFORMAT_OP_SRGBREAD |
                                       SVGA3DFORMAT_OP_SRGBWRITE |
                                       SVGA3DFORMAT_OP_SAME_FORMAT_RENDERTARGET |
                                       SVGA3DFORMAT_OP_OFFSCREEN_RENDERTARGET),

   SVGA3D_FORMAT_USAGE(V16U16,         SVGA3DFORMAT_OP_TEXTURE |
                                       SVGA3DFORMAT_OP_CUBETEXTURE |
                                       SVGA3DFORMAT_OP_VOLUMETEXTURE |
                                       SVGA3DFORMAT_OP_BUMPMAP |
                                       SVGA3DFORMAT_OP_OFFSCREENPLAIN),

   SVGA3D_FORMAT_USAGE(G16R16,         SVGA3DFORMAT_OP_TEXTURE |
                                       SVGA3DFORMAT_OP_CUBETEXTURE |
                                       SVGA3DFORMAT_OP_VOLUMETEXTURE |
                                       SVGA3DFORMAT_OP_OFFSCREENPLAIN |
                                       SVGA3DFORMAT_OP_SAME_FORMAT_RENDERTARGET |
                                       SVGA3DFORMAT_OP_OFFSCREEN_RENDERTARGET),

   SVGA3D_FORMAT_USAGE(A16B16G16R16,   SVGA3DFORMAT_OP_TEXTURE |
                                       SVGA3DFORMAT_OP_CUBETEXTURE |
                                       SVGA3DFORMAT_OP_VOLUMETEXTURE |
                                       SVGA3DFORMAT_OP_OFFSCREENPLAIN |
                                       SVGA3DFORMAT_OP_SAME_FORMAT_RENDERTARGET |
                                       SVGA3DFORMAT_OP_OFFSCREEN_RENDERTARGET),

    /*
     * Packed Video color formats
     */

    SVGA3D_FORMAT_USAGE(UYVY,          0),

    SVGA3D_FORMAT_USAGE(YUY2,          0),

    /*
     * Planar Video color formats
     */

    SVGA3D_FORMAT_USAGE(NV12,          0),

    /*
     * Alpha video color format
     */

    SVGA3D_FORMAT_USAGE(AYUV,          0),
};

/*
 * This a list of which formats multisampling will be used on.
 */
static const SVGA3dSurfaceFormat g_SVGA3dSurfaceMultisampleSupport[] = {
   SVGA3D_A8R8G8B8,
   SVGA3D_X8R8G8B8,
   SVGA3D_R5G6B5,
   SVGA3D_G16R16,
   SVGA3D_A2R10G10B10,
   SVGA3D_R_S10E5,
   SVGA3D_RG_S10E5,
   SVGA3D_ARGB_S10E5,
   SVGA3D_R_S23E8,
   SVGA3D_RG_S23E8,
   SVGA3D_Z_D16,
   SVGA3D_Z_D24X8,
   SVGA3D_Z_D24S8,
};

/*
 * This a list of which formats which can autogen mipmaps
 */
static const SVGA3dSurfaceFormat g_SVGA3dSurfaceAutogenMipmapsSupport[] = {
   SVGA3D_A8R8G8B8,
   SVGA3D_X8R8G8B8,
   SVGA3D_R5G6B5,
   SVGA3D_X1R5G5B5,
   SVGA3D_X1R5G5B5,
   SVGA3D_G16R16,
   SVGA3D_A2R10G10B10,
   SVGA3D_A16B16G16R16,
   SVGA3D_R_S10E5,
   SVGA3D_RG_S10E5,
   SVGA3D_ARGB_S10E5,
   SVGA3D_R_S23E8,
   SVGA3D_RG_S23E8,
   SVGA3D_ARGB_S23E8,
};

static INLINE const SVGA3dSurfaceDesc *
SVGA3dSurface_GetDesc(SVGA3dSurfaceFormat format) // IN
{
   ASSERT_ON_COMPILE(ARRAYSIZE(g_SVGA3dSurfaceDescs) == SVGA3D_FORMAT_MAX);

   if (format < ARRAYSIZE(g_SVGA3dSurfaceDescs)) {
      return &g_SVGA3dSurfaceDescs[format];
   }

   return &g_SVGA3dSurfaceDescs[SVGA3D_FORMAT_INVALID];
}

static INLINE Bool
SVGA3dSurface_IsLuminanceAlphaFormat(const SVGA3dSurfaceDesc *desc) // IN
{
   SVGA3dSurfaceFormat format = (SVGA3dSurfaceFormat)(desc - g_SVGA3dSurfaceDescs);

   return (format == SVGA3D_LUMINANCE4_ALPHA4) ||
          (format == SVGA3D_LUMINANCE8_ALPHA8);
}

static INLINE Bool
SVGA3dSurface_IsPackedDepthStencilFormat(const SVGA3dSurfaceDesc *desc) // IN
{
   SVGA3dSurfaceFormat format = (SVGA3dSurfaceFormat)(desc - g_SVGA3dSurfaceDescs);

   return (format == SVGA3D_Z_D24S8) || (format == SVGA3D_Z_D15S1);
}

static INLINE void
SVGA3dSurface_GetSizeInBlocks(const SVGA3dSurfaceDesc *desc,   // IN
                              const SVGA3dSize *pixelSize,     // IN
                              SVGA3dSize *blockSize)           // OUT
{
   blockSize->width = CEILING(pixelSize->width, desc->blockSize.width);
   blockSize->height = CEILING(pixelSize->height, desc->blockSize.height);
   blockSize->depth = CEILING(pixelSize->depth, desc->blockSize.depth);
}

static INLINE Bool
SVGA3dSurface_IsCompressedTexture(const SVGA3dSurfaceDesc *desc) // IN
{
   ASSERT(desc->blockDesc & SVGA3DBLOCKDESC_COMPRESSED ||
          desc->blockDesc & SVGA3DBLOCKDESC_PLANAR_YUV ||
          (desc->blockSize.width == 1 && desc->blockSize.height == 1 &&
           desc->blockSize.depth == 1));
   return desc->blockDesc & SVGA3DBLOCKDESC_COMPRESSED;
}


static INLINE Bool
SVGA3dSurface_IsPlanarSurface(const SVGA3dSurfaceDesc *desc) // IN
{
   ASSERT(desc->blockDesc & SVGA3DBLOCKDESC_COMPRESSED ||
          desc->blockDesc & SVGA3DBLOCKDESC_PLANAR_YUV ||
          (desc->blockSize.width == 1 && desc->blockSize.height == 1 &&
           desc->blockSize.depth == 1));
   return !!(desc->blockDesc & SVGA3DBLOCKDESC_PLANAR_YUV);
}


/*
 *-----------------------------------------------------------------------------
 *
 * SVGA3dSurface_CalculatePitch --
 *
 *      Calculate the pitch for an image, assuming its rows are
 *      tightly packed.
 *
 * Results:
 *      Returns a calculated pitch, in bytes.
 *
 * Side effects:
 *      None.
 *
 *-----------------------------------------------------------------------------
 */

static INLINE uint32
SVGA3dSurface_CalculatePitch(const SVGA3dSurfaceDesc *desc,  // IN
                             const SVGA3dSize *size)         // IN
{
   SVGA3dSize blocks;

   SVGA3dSurface_GetSizeInBlocks(desc, size, &blocks);
   return blocks.width * desc->pitchBytesPerBlock;
}


/*
 *-----------------------------------------------------------------------------
 *
 * SVGA3dSurface_BlockPointer --
 *
 *      Calculate a pointer to one block in a system memory image,
 *      given a 3-vector with coordinates measured in blocks.
 *
 *      Note that it's legal for the supplied vector to be outside the
 *      bounds of image->size. This is required when computing
 *      pointers into guest surfaces, which use the same slice stride
 *      as the matching host surface but which aren't necessarily the
 *      same size or pitch.
 *
 * Results:
 *      Returns a pointer to the first byte in the specified block.
 *
 * Side effects:
 *      None.
 *
 *-----------------------------------------------------------------------------
 */

static INLINE void *
SVGA3dSurface_BlockPointer(const SVGA3dSysMemImage *image,  // IN
                           uint32 xBlock,                   // IN
                           uint32 yBlock,                   // IN
                           uint32 zBlock)                   // IN
{
   SVGA3dSize blocks;
   uint8 *ptr = image->data;

   SVGA3dSurface_GetSizeInBlocks(image->desc, image->size, &blocks);

   ptr += xBlock * image->desc->bytesPerBlock;
   ptr += (yBlock + zBlock * blocks.height) * image->pitch;

   return ptr;
}


/*
 *-----------------------------------------------------------------------------
 *
 * SVGA3dSurface_GetImageBufferSize --
 *
 *      Return the number of bytes of buffer space required to store
 *      one image of a surface, optionally using the specified pitch.
 *
 *      If pitch is zero, it is assumed that rows are tightly packed.
 *
 *      This function is overflow-safe. If the result would have
 *      overflowed, instead we return MAX_UINT32.
 *
 * Results:
 *      Byte count.
 *
 * Side effects:
 *      None.
 *
 *-----------------------------------------------------------------------------
 */

static INLINE uint32
SVGA3dSurface_GetImageBufferSize(const SVGA3dSurfaceDesc *desc,   // IN
                                 const SVGA3dSize *size,          // IN
                                 const SVGA3dSize *boundingBox,   // IN
                                 uint32 pitch)                    // IN (optional)
{
   SVGA3dSize imageBlocks, boundingBlocks;
   uint32 sliceSize, totalSize;

   SVGA3dSurface_GetSizeInBlocks(desc, size, &imageBlocks);
   SVGA3dSurface_GetSizeInBlocks(desc, boundingBox, &boundingBlocks);

   if (desc->blockDesc & SVGA3DBLOCKDESC_PLANAR_YUV) {
      return imageBlocks.width * imageBlocks.height * imageBlocks.depth * desc->bytesPerBlock;
   }

   if (pitch == 0) {
      pitch = SVGA3dSurface_CalculatePitch(desc, size);
   }

   /*
    * Attempt to calculate the minimum that we can map to contain all the
    * bounding boxes.
    */
   if ((boundingBlocks.height == 1) && (boundingBlocks.depth == 1)) {
      Clamped_UMul32(&totalSize, boundingBlocks.width, desc->bytesPerBlock);
      return totalSize;
   }

   if (boundingBlocks.depth == 1) {
      Clamped_UMul32(&totalSize, boundingBlocks.height, pitch);
      return totalSize;
   }

   Clamped_UMul32(&sliceSize, imageBlocks.height, pitch);
   Clamped_UMul32(&totalSize, sliceSize, boundingBlocks.depth);

   return totalSize;
}


/*
 *-----------------------------------------------------------------------------
 *
 * SVGA3dSurface_GetPlanarBoxes --
 *
 *      Get the necessary boxes in terms of bytes that contain the input box.
 *      outBoxes should have at least 3 copy boxes.
 *
 * Results:
 *      Returns the number of copy boxes used.
 *
 * Side effects:
 *      None.
 *
 *-----------------------------------------------------------------------------
 */

static INLINE uint32
SVGA3dSurface_GetPlanarBoxes(const SVGA3dSurfaceDesc *desc,    // IN
                             const SVGA3dSize *size,           // IN
                             const SVGA3dBox *inBox,           // IN
                             SVGA3dBox *outBoxes)              // OUT
{
   if (!SVGA3dSurface_IsPlanarSurface(desc)) {
      *outBoxes = *inBox;
      return 1;
   }

   /* Only work with two planes for now */

   outBoxes[0] = *inBox;
   outBoxes[1].x = inBox->x;
   outBoxes[1].w = inBox->w;

   outBoxes[1].z = inBox->z;
   outBoxes[1].d = inBox->d;

   outBoxes[1].y = size->height + inBox->y / 2;
   outBoxes[1].h = inBox->h / 2;

   return 2;
}


/*
 *-----------------------------------------------------------------------------
 *
 * SVGA3dSurface_GetPlanarOffsets --
 *
 *      Returns the number of bytes to offset the beginning of each plane.
 *
 * Results:
 *      Returns the number of planes.
 *
 * Side effects:
 *      None.
 *
 *-----------------------------------------------------------------------------
 */

static INLINE uint32
SVGA3dSurface_GetPlanarOffsets(const SVGA3dSurfaceDesc *desc,  // IN
                               const SVGA3dSize *size,         // IN
                               uint32 *offsets)                // OUT
{
   if (!SVGA3dSurface_IsPlanarSurface(desc)) {
      offsets[0] = 0;
      return 1;
   }

   /* Only work with two planes for now */

   offsets[0] = 0;
   offsets[1] = size->width * size->height;

   return 2;
}

#endif   /* _SVGA3D_SURFACEDEFS_H_ */
