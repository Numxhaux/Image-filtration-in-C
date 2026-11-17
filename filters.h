#ifndef FILTERS_H
#define FILTERS_H

#include "structure.h"
#include <math.h>

void grayscale(Image *img)
{
    int i,j,avg;
    int dataLen=img->height*img->width*img->bytesPerPixel;
    for(i=0;i<dataLen;i+=img->bytesPerPixel)
    {
        for(j=0,avg=0;j<img->bytesPerPixel;j++)
         avg+=img->pixel_value[i+j];

        for(j=0,avg/=img->bytesPerPixel;j<img->bytesPerPixel;j++)
         img->pixel_value[i+j]=avg;

    }
}

void blur(Image *img)
{
    int dataLen=img->height*img->width*img->bytesPerPixel;
    int i,j,k,sum;
    unsigned char *tmp = (unsigned char*)malloc(sizeof(unsigned char) * dataLen);
    if (tmp == NULL) {
        fprintf(stderr, "Failed to allocate memory\n");
        return;
    }
    
    memcpy(tmp,img->pixel_value,dataLen);

    for(i=1;i<img->height-1;i++)
    {
        for(j=1;j<img->width-1;j++)
        {
            for(k=0;k<img->bytesPerPixel;k++)
            {
                sum=0;
                sum=tmp[(i - 1) * img->width * img->bytesPerPixel + (j - 1) * img->bytesPerPixel + k] +
                    tmp[(i - 1) * img->width * img->bytesPerPixel + j * img->bytesPerPixel + k] +
                    tmp[(i - 1) * img->width * img->bytesPerPixel + (j + 1) * img->bytesPerPixel + k] +
                    tmp[i * img->width * img->bytesPerPixel + (j - 1) * img->bytesPerPixel + k] +
                    tmp[i * img->width * img->bytesPerPixel + j * img->bytesPerPixel + k] +
                    tmp[i * img->width * img->bytesPerPixel + (j + 1) * img->bytesPerPixel + k] +
                    tmp[(i + 1) * img->width * img->bytesPerPixel + (j - 1) * img->bytesPerPixel + k] +
                    tmp[(i + 1) * img->width * img->bytesPerPixel + j * img->bytesPerPixel + k] +
                    tmp[(i + 1) * img->width * img->bytesPerPixel + (j + 1) * img->bytesPerPixel + k];

                sum /= 9;

                img->pixel_value[i * img->width * img->bytesPerPixel + j * img->bytesPerPixel + k] = (unsigned char)sum;
            }
        }
    }
    free(tmp);
}



void sharp(Image *img)
{
    // Sharping Mask:
    //                     {-1, -1, -1},
    //                     {-1,  9, -1},
    //                     {-1, -1, -1}};
    
    int i,j,k,sum,m,n;
    int dataLen=img->height*img->width*img->bytesPerPixel;
    unsigned char *tmp=(unsigned char*)malloc(sizeof(unsigned char)*dataLen);
    if (tmp == NULL) {
        fprintf(stderr, "Failed to allocate memory\n");
        return;
    }
    memcpy(tmp, img->pixel_value, dataLen);
    int mask[3][3] = {{-1, -1, -1},
                      {-1,  9, -1},
                      {-1, -1, -1}};
    
    for (i = 1; i < img-> height - 1; i++) {
        for (j = 1; j < img->width - 1; j++) {
            for (k = 0; k < img->bytesPerPixel; k++) {
                sum = 0;
                for (m = -1; m <= 1; m++) {
                    for (n = -1; n <= 1; n++) {
                        sum += mask[m + 1][n + 1] * 
                            tmp[(i + m) * img->width * img->bytesPerPixel + (j + n) * img->bytesPerPixel + k];
                    }
                }
                sum = fmin(255, fmax(0, sum)); 
                img->pixel_value[i * img->width * img->bytesPerPixel + j * img->bytesPerPixel + k] = 
                    (unsigned char) sum;
            }
        }
    }

    free(tmp);

}

void reflector(Image *img)
{
    int dataLen=img->height*img->width*img->bytesPerPixel;
    int i,j,k;
    unsigned char *tmp=(unsigned char*)malloc(sizeof(unsigned char)*dataLen);
    if (tmp == NULL) {
        fprintf(stderr, "Failed to allocate memory\n");
        return;
    }
    memcpy(tmp,img->pixel_value,dataLen);

    for(i=0;i<img->height;i++)
    {
        for(j=0;j<img->width;j++)
        {
            for(k=0;k<img->bytesPerPixel;k++)
                img->pixel_value[i * img->width * img->bytesPerPixel + j * img->bytesPerPixel + k]=tmp[i * img->width * img->bytesPerPixel + (img->width-j-1) * img->bytesPerPixel + k];
        }
    }
    free(tmp);
}

void sobelEdgeDetection(Image *img)
{
    // Sobel kernels, applied to the luminance (grayscale) of each pixel:
    // Sobel_X = [-1, 0, 1; -2, 0, 2; -1, 0, 1]
    // Sobel_Y = [-1, -2, -1; 0, 0, 0; 1, 2, 1]
    static const int kx[3][3] = {{-1, 0, 1}, {-2, 0, 2}, {-1, 0, 1}};
    static const int ky[3][3] = {{-1, -2, -1}, {0, 0, 0}, {1, 2, 1}};

    int w = img->width, h = img->height, bpp = img->bytesPerPixel;
    int i, j, k, m, n;
    unsigned char *lum = (unsigned char*)malloc((size_t)w * h);
    if (lum == NULL) {
        fprintf(stderr, "Failed to allocate memory\n");
        return;
    }

    // Luminance from BGR (BMP stores blue, green, red).
    for (i = 0; i < w * h; i++) {
        const unsigned char *p = img->pixel_value + (size_t)i * bpp;
        lum[i] = (unsigned char)((114 * p[0] + 587 * p[1] + 299 * p[2]) / 1000);
    }

    for (i = 0; i < h; i++) {
        for (j = 0; j < w; j++) {
            int G = 0;
            if (i > 0 && i < h - 1 && j > 0 && j < w - 1) {
                int Gx = 0, Gy = 0;
                for (m = -1; m <= 1; m++)
                    for (n = -1; n <= 1; n++) {
                        int v = lum[(i + m) * w + (j + n)];
                        Gx += kx[m + 1][n + 1] * v;
                        Gy += ky[m + 1][n + 1] * v;
                    }
                G = (int)sqrt((double)(Gx * Gx + Gy * Gy));
                if (G > 255) G = 255;
            }
            for (k = 0; k < bpp; k++)
                img->pixel_value[((size_t)i * w + j) * bpp + k] = (unsigned char)G;
        }
    }
    free(lum);
}

void negativeImage(Image *img)
{
    int dataLen=img->height*img->width*img->bytesPerPixel;
    int i;
    for(i=0;i<dataLen;i++)
        img->pixel_value[i]=255-img->pixel_value[i];
}

void filter(Image *img,int filterIndex)
{
    if(filterIndex<0 || filterIndex>6)
    {
        printf("\nInvalid Filter Index");
        return;
    }
    else if(filterIndex==0)
        return;
    else if (filterIndex == 1)
        grayscale(img);
    else if (filterIndex == 2)
        blur(img);
    else if (filterIndex == 3)
        sharp(img);
    else if (filterIndex == 4)
        sobelEdgeDetection(img);
    else if (filterIndex == 5)
        reflector(img);
    else if (filterIndex == 6)
        negativeImage(img);
}

#endif
