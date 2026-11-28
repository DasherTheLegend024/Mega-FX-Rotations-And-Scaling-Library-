# Mega-FX Rotations And Scaling Library

Prototype software rotation + scaling demo for Mega Drive/Genesis.

## Build
Requires SGDK. Set `SGDK` env var and run `make`.

## Library API
See `src/rotlib.h`. Functions: `rotlib_init`, `rotlib_set_angle`, `rotlib_set_scale`, `rotlib_draw`.

## Design
- Only 180 angles computed in software (lookup tables).
- Logical angle 0..359; internal angle = angle % 180.
- Between 90 and 270 degrees both H and V flipping are applied,
  creating the illusion of a full 360-degree rotation.
- Scale clamped to 0.5x..2.0x (fixed point 8.8).