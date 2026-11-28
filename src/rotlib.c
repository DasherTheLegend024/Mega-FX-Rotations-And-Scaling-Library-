#include "rotlib.h"
#include <math.h>

/* Lookup tables: cos/sin for 180 angles, fixed point 16.16 */
static s32 cos_tab[ROTLIB_ANGLES];
static s32 sin_tab[ROTLIB_ANGLES];

static u16 angle_full = 0;      /* logical angle 0..359 */
static u16 angle_int  = 0;      /* internal computed angle 0..179 */
static u8  flip_h = 0;
static u8  flip_v = 0;
static u16 scale  = ROTLIB_SCALE_ONE;

void rotlib_init(void)
{
    for (int i = 0; i < ROTLIB_ANGLES; i++)
    {
        /* angle in radians */
        float a = (float)i * 3.14159265f / 180.0f;
        cos_tab[i] = (s32)(cosf(a) * 65536.0f);
        sin_tab[i] = (s32)(sinf(a) * 65536.0f);
    }
    angle_full = 0;
    angle_int  = 0;
    flip_h = 0;
    flip_v = 0;
    scale  = ROTLIB_SCALE_ONE;
}

void rotlib_set_angle(u16 angle)
{
    /* normalise to 0..359 */
    angle %= 360;

    /* reset behaviour: if the running angle passes 179 or 359 it wraps.
     * Here we recompute from the supplied value. */
    angle_full = angle;

    /* internal angle only covers 0..179 */
    if (angle >= 180) angle_int = angle - 180;
    else              angle_int = angle;

    /* clamp to 0..179 safety */
    if (angle_int > 179) angle_int = 0;

    /* flipping in both directions between 90 and 270 degrees */
    if (angle >= 90 && angle < 270)
    {
        flip_h = 1;
        flip_v = 1;
    }
    else
    {
        flip_h = 0;
        flip_v = 0;
    }
}

void rotlib_set_scale(u16 sc)
{
    if (sc < ROTLIB_SCALE_MIN) sc = ROTLIB_SCALE_MIN;
    if (sc > ROTLIB_SCALE_MAX) sc = ROTLIB_SCALE_MAX;
    scale = sc;
}

u16 rotlib_get_angle(void)          { return angle_full; }
u16 rotlib_get_internal_angle(void) { return angle_int; }
u8  rotlib_get_flip_h(void)         { return flip_h; }
u8  rotlib_get_flip_v(void)         { return flip_v; }
u16 rotlib_get_scale(void)          { return scale; }

/* Draw rotated/scaled sprite into BMP framebuffer. */
void rotlib_draw(const u8 *src, u16 w, u16 h, s16 dstX, s16 dstY)
{
    if (!src) return;

    s32 c = cos_tab[angle_int];
    s32 s = sin_tab[angle_int];

    /* output size based on scale */
    s16 ow = (s16)(( (s32)w * scale ) >> 8);
    s16 oh = (s16)(( (s32)h * scale ) >> 8);
    if (ow < 1) ow = 1;
    if (oh < 1) oh = 1;

    s32 cx = w  / 2;
    s32 cy = h  / 2;
    s32 ocx = ow / 2;
    s32 ocy = oh / 2;

    /* inverse scale (8.8) */
    u16 inv_scale = (u16)(( (s32)ROTLIB_SCALE_ONE * ROTLIB_SCALE_ONE ) / scale);

    for (s16 y = 0; y < oh; y++)
    {
        for (s16 x = 0; x < ow; x++)
        {
            /* destination relative to center */
            s32 dx = x - ocx;
            s32 dy = y - ocy;

            /* undo scale */
            s32 sx = (dx * inv_scale) >> 8;
            s32 sy = (dy * inv_scale) >> 8;

            /* inverse rotation */
            s32 rx = ( sx * c + sy * s ) >> 16;
            s32 ry = (-sx * s + sy * c ) >> 16;

            /* apply flips */
            if (flip_h) rx = -rx;
            if (flip_v) ry = -ry;

            s16 px = (s16)(rx + cx);
            s16 py = (s16)(ry + cy);

            if (px < 0 || py < 0 || px >= w || py >= h) continue;

            u8 col = src[py * w + px];
            if (col == 0) continue; /* transparent */

            BMP_drawPixel(dstX + x, dstY + y, col);
        }
    }
}