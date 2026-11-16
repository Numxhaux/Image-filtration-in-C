#include "read_write_header.h"
#include "filters.h"

#define MAX 200

static const char *suffixes[] = {"_orig", "_gray", "_blur", "_sharp", "_edge", "_reflected", "_negative"};

int main(void)
{
    char path[MAX];
    int filterIndex;

    printf("\nPlease enter the address of Image      : ");
    if (!fgets(path, sizeof path, stdin))
    {
        fprintf(stderr, "Error: no path given\n");
        return 1;
    }
    path[strcspn(path, "\r\n")] = '\0'; // Remove trailing newline

    printf("\nFilters:\n");
    printf("\nFor Original                                   enter : 0\n");
    printf("\nFor Grayscale                                  enter : 1\n");
    printf("\nFor Blur                                       enter : 2\n");
    printf("\nFor Sharp                                      enter : 3\n");
    printf("\nFor Sobel edge detection                       enter : 4\n");
    printf("\nFor Reflector                                  enter : 5\n");
    printf("\nFor Negative                                   enter : 6\n");
    printf("\nPlease select the Filter for the Image : ");
    if (scanf("%d", &filterIndex) != 1 || filterIndex < 0 || filterIndex > 6)
    {
        fprintf(stderr, "\nError: invalid filter index (expected 0-6)\n");
        return 1;
    }

    Image *img = getImageData(path);
    if (!img)
        return 1;

    // Output name: input name without its extension + suffix + ".bmp"
    char *outputFilename = malloc(strlen(path) + 16);
    if (!outputFilename)
    {
        fprintf(stderr, "Error: memory allocation failed\n");
        freeImage(img);
        return 1;
    }
    strcpy(outputFilename, path);
    char *dot = strrchr(outputFilename, '.');
    char *slash = strrchr(outputFilename, '/');
    if (dot && (!slash || dot > slash))
        *dot = '\0';
    strcat(outputFilename, suffixes[filterIndex]);
    strcat(outputFilename, ".bmp");

    filter(img, filterIndex);

    int rc = writeBMP(outputFilename, img);
    if (rc == 0)
        printf("\nNew filtered image has been created at %s\n", outputFilename);

    free(outputFilename);
    freeImage(img);
    return rc == 0 ? 0 : 1;
}
