# Image filtration in C

A small command-line program that applies one of six filters to a 24-bit BMP image, written in plain C with no dependencies.

This was my first-year (2024) learning project. It is kept public as a readable example of reading a BMP file by hand and running 3×3 convolution kernels over it. It is not a general-purpose image library.

![The six filters applied to the sample snail image](docs/filters.png)

## Build and run

Needs a C11 compiler and `make`.

```bash
make
./imgfilter
```

The program asks for an image path and a filter number:

| # | Filter | How it works |
|---|---|---|
| 0 | Original | Writes the image back unchanged |
| 1 | Grayscale | Average of the three channels |
| 2 | Blur | 3×3 box blur |
| 3 | Sharpen | 3×3 kernel, centre 9 and neighbours −1 |
| 4 | Sobel edges | Sobel X/Y kernels on the luminance, gradient magnitude |
| 5 | Reflect | Mirrors the image horizontally |
| 6 | Negative | 255 − value for every channel |

The result is written next to the input with a suffix, for example `samples/snail.bmp` → `samples/snail_edge.bmp`.

You can also pipe the answers in:

```bash
printf 'samples/snail.bmp\n4\n' | ./imgfilter
```

## Tests

```bash
make check
```

This builds with AddressSanitizer and UBSan, runs every filter on every image in `samples/`, checks that filter 0 reproduces a padded image byte for byte, and checks that an 8-bit BMP is rejected. CI runs the same target.

## Limits

- Only **24-bit uncompressed BMP** is supported. Other files (8-bit palette BMPs, compressed BMPs, PNG, JPEG) are rejected with an error message.
- The border pixels are left unchanged by blur and sharpen, and set to black by Sobel.
- The menu is interactive; there are no command-line flags.

## Code layout

- `main.c`: the menu and output file naming.
- `read_write_header.h`: reading and writing 24-bit BMP files (header parsing, row padding).
- `filters.h`: the six filters.
- `structure.h`: the `Image` struct.

## Resources used

- [abhijitnathwani/image-processing](https://github.com/abhijitnathwani/image-processing) and the accompanying [blog post](https://abhijitnathwani.github.io/blog/2017/12/19/Introduction-to-Image-Processing-using-C)
- Dwayne Phillips, [*Image Processing in C*](https://homepages.inf.ed.ac.uk/rbf/BOOKS/PHILLIPS/cips2ed.pdf)
- [CS50 pset4 filter discussion on Code Review Stack Exchange](https://codereview.stackexchange.com/questions/240836/cs50-pset4-filter-image-filters-in-c)
- [skobki.com: apply a filter to an image in C](https://skobki.com/en/c-language-apply-a-filter-to-an-image/)

## License

MIT. See [LICENSE](LICENSE).
