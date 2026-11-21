# Image filtration in C

[![CI](https://github.com/lakshyajain-0291/Image-filtration-in-C/actions/workflows/ci.yml/badge.svg)](https://github.com/lakshyajain-0291/Image-filtration-in-C/actions/workflows/ci.yml)

A tiny, dependency-free image filter tool in plain C. It reads a 24-bit BMP by hand (no image library), runs a 3×3 kernel or pixel operation over it, and writes the result back as a BMP.

The code is small enough to read in one sitting, which makes it useful as a reference for BMP parsing (headers, row padding, bottom-up rows) and simple convolution.

![Every filter applied to the sample snail image](docs/filters.png)

## Quick start

Needs a C11 compiler and `make`. Linux and macOS work out of the box. On Windows, use MSYS2/MinGW or WSL.

```bash
git clone https://github.com/lakshyajain-0291/Image-filtration-in-C.git
cd Image-filtration-in-C
make
./imgfilter edge samples/snail.bmp            # writes samples/snail_edge.bmp
./imgfilter blur samples/snail.bmp out.bmp    # choose the output name
./imgfilter                                   # interactive menu
```

## Filters

| # | Name | What it does |
|---|---|---|
| 0 | `orig` | Writes the image back unchanged |
| 1 | `gray` | Grayscale: average of the three channels |
| 2 | `blur` | 3×3 box blur |
| 3 | `sharp` | 3×3 sharpen kernel (centre 9, neighbours −1) |
| 4 | `edge` | Sobel X/Y kernels on the luminance, gradient magnitude |
| 5 | `reflect` | Mirrors the image horizontally |
| 6 | `negative` | 255 − value for every channel |

`./imgfilter --list` prints the same table.

## Tests

```bash
make check
```

This builds with AddressSanitizer and UBSan, then:
- runs every filter on every image in `samples/` and compares the outputs with the hashes in `tests/golden.sha256`;
- checks that `orig` reproduces a padded image byte for byte;
- checks that an unsupported 8-bit BMP is rejected with an error;
- checks the interactive menu.

CI runs the same target on every push and pull request. If you change a filter on purpose, run `make golden` and commit the new hashes.

## Limits

- Only **24-bit uncompressed BMP** is supported. Anything else (8-bit palette BMPs, compressed BMPs, PNG, JPEG) is rejected with a clear error. To convert an image first: `convert in.png -type TrueColor BMP3:in.bmp` (ImageMagick).
- Blur and sharpen leave the 1-pixel border unchanged; Sobel sets it to black.

## Code layout

| File | Contents |
|---|---|
| `main.c` | Command line, interactive menu, output naming |
| `read_write_header.h` | Reading and writing 24-bit BMP files |
| `filters.h` | The filters |
| `structure.h` | The `Image` struct |
| `tests/golden.sha256` | Expected output hashes for `make check` |

## Contributing

Issues and pull requests are welcome. See [CONTRIBUTING.md](CONTRIBUTING.md). Issues labelled `good first issue` are small and self-contained.

## Background

This started in 2024 as my first-year C project at IIT Jodhpur. It has since been cleaned up: the header parsing was rewritten, the crash bugs were fixed, Sobel was corrected, and a command line, tests and CI were added.

Resources that helped:
- [abhijitnathwani/image-processing](https://github.com/abhijitnathwani/image-processing) and the accompanying [blog post](https://abhijitnathwani.github.io/blog/2017/12/19/Introduction-to-Image-Processing-using-C)
- Dwayne Phillips, [*Image Processing in C*](https://homepages.inf.ed.ac.uk/rbf/BOOKS/PHILLIPS/cips2ed.pdf)
- [CS50 pset4 filter discussion on Code Review Stack Exchange](https://codereview.stackexchange.com/questions/240836/cs50-pset4-filter-image-filters-in-c)
- [skobki.com: apply a filter to an image in C](https://skobki.com/en/c-language-apply-a-filter-to-an-image/)

## License

MIT. See [LICENSE](LICENSE).
