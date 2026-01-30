# photosep

A collection of simple BMP image processing tools I wrote over a decade ago to
help with photo archiving. This is not particularly useful to anyone — I'm just
putting it on GitHub for posterity.

## Tools

- **photosep** — Segments a large BMP image into contiguous regions based on
  color thresholds, extracting each region as a separate JPEG (requires
  ImageMagick's `convert`).
- **flip_rb / flip_rg / flip_gb** — Swap color channels in a BMP image
  (red/blue, red/green, green/blue).
- **setwhite** — Converts pure red pixels to white in a BMP image.
- **shift** — Shifts image pixels horizontally by 28 pixels with wrapping.

## Building

```
make
```

Requires `gcc`. Each `.c` file is compiled into a standalone executable.
