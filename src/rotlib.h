#ifndef ROTLIB_H
#define ROTLIB_H

#include <genesis.h>

/* Software rotation + scaling library for Mega Drive.
 * Only 180 angles (0..179) are computed in software.
 * Flipping horizontally and vertically between 90 and 270
 * degrees creates the illusion of a full 360 degree rotation.
 */

/* Scale is fixed point 8.8: 0.5x = 0x0080, 1.0x = 0x0100, 2.0x = 0x0200 */
#define ROTLIB_SCALE_MIN  0x0080
#define ROTLIB_SCALE_MAX  0x0200
#define ROTLIB_SCALE_ONE  0x0100

/* Number of angles computed in software */
#define ROTLIB_ANGLES 180

void rotlib_init(void);

/* Set the logical angle in degrees (0..359). Internally only 0..179 is
 * computed; the rest is reproduced through H/V flipping. */
void rotlib_set_angle(u16 angle);

/* Set scale (fixed point 8.8), clamped to [0.5x, 2.0x]. */
void rotlib_set_scale(u16 scale);

/* Draw a source bitmap (w x h, 8bpp indices into palette) rotated/scaled
 * into the BMP framebuffer at (dstX,dstY) using the current angle/scale. */
void rotlib_draw(const u8 *src, u16 w, u16 h, s16 dstX, s16 dstY);

/* Accessors (useful for HUD/debug). */
u16 rotlib_get_angle(void);
u16 rotlib_get_internal_angle(void);
u8  rotlib_get_flip_h(void);
u8  rotlib_get_flip_v(void);
u16 rotlib_get_scale(void);

#endif /* ROTLIB_H */