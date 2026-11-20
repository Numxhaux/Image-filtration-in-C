#include "read_write_header.h"
#include "filters.h"

#define MAX 200
#define NUM_FILTERS 7

static const char *names[NUM_FILTERS] = {"orig", "gray", "blur", "sharp", "edge", "reflect", "negative"};
static const char *suffixes[NUM_FILTERS] = {"_orig", "_gray", "_blur", "_sharp", "_edge", "_reflected", "_negative"};
static const char *descriptions[NUM_FILTERS] = {
    "copy the image unchanged",
    "grayscale (average of the channels)",
    "3x3 box blur",
    "3x3 sharpen",
    "Sobel edge detection on luminance",
    "mirror horizontally",
    "negative (255 - value)",
};

static void usage(FILE *out, const char *prog)
{
    fprintf(out,
            "Usage:\n"
            "  %s                          interactive menu\n"
            "  %s FILTER INPUT.bmp [OUTPUT.bmp]\n"
            "  %s --list | --help\n\n"
            "FILTER is a name or a number:\n",
            prog, prog, prog);
    for (int i = 0; i < NUM_FILTERS; i++)
        fprintf(out, "  %d  %-9s %s\n", i, names[i], descriptions[i]);
    fprintf(out, "\nWithout OUTPUT, the result is written next to INPUT with a suffix (snail.bmp -> snail_edge.bmp).\n"
                 "Only 24-bit uncompressed BMP files are supported.\n");
}

/* Accepts "0".."6" or a filter name. Returns -1 if unknown. */
static int parseFilter(const char *s)
{
    if (s[0] >= '0' && s[0] <= '9' && s[1] == '\0')
        return s[0] - '0' < NUM_FILTERS ? s[0] - '0' : -1;
    for (int i = 0; i < NUM_FILTERS; i++)
        if (strcmp(s, names[i]) == 0)
            return i;
    if (strcmp(s, "reflected") == 0 || strcmp(s, "mirror") == 0)
        return 5;
    if (strcmp(s, "sobel") == 0)
        return 4;
    return -1;
}

/* Input name without its extension + suffix + ".bmp". Caller frees. */
static char *defaultOutputName(const char *path, int filterIndex)
{
    char *out = malloc(strlen(path) + 16);
    if (!out)
        return NULL;
    strcpy(out, path);
    char *dot = strrchr(out, '.');
    char *slash = strrchr(out, '/');
    if (dot && (!slash || dot > slash))
        *dot = '\0';
    strcat(out, suffixes[filterIndex]);
    strcat(out, ".bmp");
    return out;
}

static int run(const char *input, const char *output, int filterIndex)
{
    Image *img = getImageData(input);
    if (!img)
        return 1;

    char *generated = NULL;
    if (!output)
    {
        generated = defaultOutputName(input, filterIndex);
        if (!generated)
        {
            fprintf(stderr, "Error: memory allocation failed\n");
            freeImage(img);
            return 1;
        }
        output = generated;
    }

    filter(img, filterIndex);
    int rc = writeBMP(output, img);
    if (rc == 0)
        printf("New filtered image has been created at %s\n", output);

    free(generated);
    freeImage(img);
    return rc == 0 ? 0 : 1;
}

static int interactive(void)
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
    for (int i = 0; i < NUM_FILTERS; i++)
        printf("\n  %d  %s", i, descriptions[i]);
    printf("\n\nPlease select the Filter for the Image : ");
    if (scanf("%d", &filterIndex) != 1 || filterIndex < 0 || filterIndex >= NUM_FILTERS)
    {
        fprintf(stderr, "\nError: invalid filter index (expected 0-6)\n");
        return 1;
    }
    printf("\n");
    return run(path, NULL, filterIndex);
}

int main(int argc, char **argv)
{
    if (argc == 1)
        return interactive();

    if (strcmp(argv[1], "--help") == 0 || strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "--list") == 0)
    {
        usage(stdout, argv[0]);
        return 0;
    }

    if (argc < 3 || argc > 4)
    {
        usage(stderr, argv[0]);
        return 2;
    }

    int filterIndex = parseFilter(argv[1]);
    if (filterIndex < 0)
    {
        fprintf(stderr, "Error: unknown filter '%s' (see --list)\n", argv[1]);
        return 2;
    }
    return run(argv[2], argc == 4 ? argv[3] : NULL, filterIndex);
}
