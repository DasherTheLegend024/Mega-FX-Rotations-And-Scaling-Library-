#include <genesis.h>
#include "rotlib.h"

/* A small 16x16 test sprite (index 1 = visible, 0 = transparent) */
static const u8 sprite[16*16] = {
    0,0,0,0,0,0,1,1,1,1,0,0,0,0,0,0,
    0,0,0,0,1,1,1,1,1,1,1,1,0,0,0,0,
    0,0,0,1,1,1,1,1,1,1,1,1,1,0,0,0,
    0,0,1,1,1,0,0,1,1,0,0,1,1,1,0,0,
    0,1,1,1,0,0,0,1,1,0,0,0,1,1,1,0,
    0,1,1,0,0,0,0,1,1,0,0,0,0,1,1,0,
    1,1,1,0,0,0,0,1,1,0,0,0,0,1,1,1,
    1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
    1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
    1,1,1,0,0,0,0,1,1,0,0,0,0,1,1,1,
    0,1,1,0,0,0,0,1,1,0,0,0,0,1,1,0,
    0,1,1,1,0,0,0,1,1,0,0,0,1,1,1,0,
    0,0,1,1,1,0,0,1,1,0,0,1,1,1,0,0,
    0,0,0,1,1,1,1,1,1,1,1,1,1,0,0,0,
    0,0,0,0,1,1,1,1,1,1,1,1,0,0,0,0,
    0,0,0,0,0,0,1,1,1,1,0,0,0,0,0,0,
};

int main(void)
{
    /* init BMP mode 320x224 */
    BMP_init(TRUE, 0, 0);
    VDP_setScreenWidth320();
    rotlib_init();

    u16 ang = 0;
    u16 sc  = ROTLIB_SCALE_ONE;
    s8  sdir = 1;

    while (1)
    {
        /* clear framebuffer */
        BMP_clear();

        /* update angle (0..359) */
        ang++;
        if (ang > 359) ang = 0;
        rotlib_set_angle(ang);

        /* bounce scale 0.5..2.0 */
        sc += sdir * 4;
        if (sc >= ROTLIB_SCALE_MAX) { sc = ROTLIB_SCALE_MAX; sdir = -1; }
        if (sc <= ROTLIB_SCALE_MIN) { sc = ROTLIB_SCALE_MIN; sdir =  1; }
        rotlib_set_scale(sc);

        /* draw centered */
        rotlib_draw(sprite, 16, 16, 160 - 16, 112 - 16);

        /* wait VBL */
        SYS_doVBlankProcess();
    }
    return 0;
}