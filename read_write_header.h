#ifndef READ_WRITE_HEADER_H
#define READ_WRITE_HEADER_H

#include "structure.h"

/* Largest side we accept, so width * height * 3 never overflows. */
#define MAX_SIDE 20000

void freeImage(Image *img)
{
    if (img)
    {
        free(img->pixel_value);
        free(img->header);
        free(img);
    }
}

static unsigned int readLE16(const unsigned char *p)
{
    return (unsigned int)p[0] | ((unsigned int)p[1] << 8);
}

static unsigned long readLE32(const unsigned char *p)
{
    return (unsigned long)p[0] | ((unsigned long)p[1] << 8) |
           ((unsigned long)p[2] << 16) | ((unsigned long)p[3] << 24);
}

static int rowPadding(int width)
{
    return (4 - (width * 3) % 4) % 4;
}

/* Reads a 24-bit uncompressed BMP. Returns NULL (with a message) for anything else. */
Image *getImageData(const char *path)
{
    FILE *file = fopen(path, "rb");
    if (!file)
    {
        fprintf(stderr, "Error: unable to open file %s\n", path);
        return NULL;
    }

    unsigned char h[54];
    if (fread(h, 1, sizeof h, file) != sizeof h || h[0] != 'B' || h[1] != 'M')
    {
        fprintf(stderr, "Error: %s is not a BMP file\n", path);
        fclose(file);
        return NULL;
    }

    unsigned long offset = readLE32(h + 10);
    long width = (long)(int)readLE32(h + 18);   /* signed int32 */
    long height = (long)(int)readLE32(h + 22);  /* negative = top-down rows */
    unsigned int bpp = readLE16(h + 28);
    unsigned long compression = readLE32(h + 30);

    if (bpp != 24 || compression != 0)
    {
        fprintf(stderr, "Error: only 24-bit uncompressed BMP is supported (this file is %u-bit%s)\n",
                bpp, compression ? ", compressed" : "");
        fclose(file);
        return NULL;
    }
    if (height < 0)
        height = -height; /* row order does not matter to the filters; header is kept as-is */
    if (width <= 0 || height <= 0 || width > MAX_SIDE || height > MAX_SIDE || offset < 54 || offset > 1 << 20)
    {
        fprintf(stderr, "Error: invalid BMP header in %s\n", path);
        fclose(file);
        return NULL;
    }

    Image *img = calloc(1, sizeof(Image));
    if (!img)
    {
        fprintf(stderr, "Error: memory allocation failed\n");
        fclose(file);
        return NULL;
    }
    img->width = (int)width;
    img->height = (int)height;
    img->bytesPerPixel = 3;
    img->header_size = (long)offset;

    size_t rowBytes = (size_t)img->width * 3;
    img->header = malloc((size_t)offset);
    img->pixel_value = malloc(rowBytes * (size_t)img->height);
    if (!img->header || !img->pixel_value)
    {
        fprintf(stderr, "Error: memory allocation failed\n");
        fclose(file);
        freeImage(img);
        return NULL;
    }

    /* Keep the whole header (including any extra header bytes) to write it back unchanged. */
    if (fseek(file, 0, SEEK_SET) != 0 || fread(img->header, 1, (size_t)offset, file) != (size_t)offset)
    {
        fprintf(stderr, "Error: truncated BMP header in %s\n", path);
        fclose(file);
        freeImage(img);
        return NULL;
    }

    int padding = rowPadding(img->width);
    for (int i = 0; i < img->height; i++)
    {
        if (fread(img->pixel_value + (size_t)i * rowBytes, 1, rowBytes, file) != rowBytes ||
            fseek(file, padding, SEEK_CUR) != 0)
        {
            fprintf(stderr, "Error: truncated pixel data in %s\n", path);
            fclose(file);
            freeImage(img);
            return NULL;
        }
    }

    fclose(file);
    return img;
}

/* Writes the image as a 24-bit BMP using the header read from the original file. Returns 0 on success. */
int writeBMP(const char *path, const Image *img)
{
    FILE *file = fopen(path, "wb");
    if (!file)
    {
        fprintf(stderr, "Error: unable to create file %s\n", path);
        return -1;
    }

    size_t rowBytes = (size_t)img->width * 3;
    static const unsigned char zeros[3] = {0, 0, 0};
    int padding = rowPadding(img->width);
    int ok = fwrite(img->header, 1, (size_t)img->header_size, file) == (size_t)img->header_size;

    for (int i = 0; ok && i < img->height; i++)
    {
        ok = fwrite(img->pixel_value + (size_t)i * rowBytes, 1, rowBytes, file) == rowBytes &&
             fwrite(zeros, 1, (size_t)padding, file) == (size_t)padding;
    }

    if (fclose(file) != 0 || !ok)
    {
        fprintf(stderr, "Error: failed to write %s\n", path);
        return -1;
    }
    return 0;
}

#endif
