#ifndef STRUCTURE_H
#define STRUCTURE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct
{
    int height;
    int width;
    int bytesPerPixel;            /* always 3: only 24-bit BMP is supported */
    unsigned char *pixel_value;   /* rows of BGR pixels, no padding */
    unsigned char *header;        /* original header bytes, written back unchanged */
    long header_size;             /* = pixel data offset in the file */
} Image;

#endif
