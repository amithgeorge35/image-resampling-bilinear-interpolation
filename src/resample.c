#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define max(x, y) ((x) > (y) ? (x) : (y))
#define min(x, y) ((x) < (y) ? (x) : (y))

int xdim;
int ydim;
int maxraw;
unsigned char *image;

void ReadPGM(FILE*);
void WritePGM(FILE*);
unsigned char bilinear_interpolation(float, float);

int main(int argc, char **argv)
{
    int i, j;
    FILE *fp;
    float t;

    if (argc != 4)
    {
        printf("Usage: %s <input_ppm> <output_ppm> <scale_factor>\n", argv[0]);
        exit(1);
    }

    t = atof(argv[3]); // Convert the scale factor argument to a float
    if (t <= 0)
    {
        printf("Scale factor must be a positive number.\n");
        exit(1);
    }

    /* begin reading PGM.... */
    printf("begin reading PGM.... \n");
    if ((fp = fopen(argv[1], "rb")) == NULL)
    {
        printf("read error...\n");
        exit(1);
    }
    ReadPGM(fp);

    // Calculate dimensions of the output image
    int xdim_out = (int)(xdim * t);
    int ydim_out = (int)(ydim * t);
    unsigned char *resampled_image = (unsigned char *)malloc(sizeof(unsigned char) * xdim_out * ydim_out);

    // Resample the image
    for (j = 0; j < ydim_out; j++)
    {
        for (i = 0; i < xdim_out; i++)
        {
            float x = (float)i / t;
            float y = (float)j / t;
            resampled_image[j * xdim_out + i] = bilinear_interpolation(x, y);
        }
    }

    /* Begin writing PGM.... */
    printf("Begin writing PGM.... \n");
    if ((fp = fopen(argv[2], "wb")) == NULL)
    {
        printf("write pgm error....\n");
        exit(1);
    }
    // Write the resampled image
    xdim = xdim_out;
    ydim = ydim_out;
    image = resampled_image;
    WritePGM(fp);

    free(resampled_image);
    free(image); // Free the original image

    return 0;
}

void ReadPGM(FILE *fp)
{
    int c;
    char buf[1024];

    while ((c = fgetc(fp)) == '#')
        fgets(buf, 1024, fp);
    ungetc(c, fp);
    if (fscanf(fp, "P%d\n", &c) != 1)
    {
        printf("read error ....");
        exit(1);
    }
    if (c != 5 && c != 2)
    {
        printf("read error ....");
        exit(1);
    }

    if (c == 5)
    {
        while ((c = fgetc(fp)) == '#')
            fgets(buf, 1024, fp);
        ungetc(c, fp);
        if (fscanf(fp, "%d%d%d", &xdim, &ydim, &maxraw) != 3)
        {
            printf("failed to read width/height/max\n");
            exit(1);
        }
        printf("Width=%d, Height=%d \nMaximum=%d\n", xdim, ydim, maxraw);

        image = (unsigned char *)malloc(sizeof(unsigned char) * xdim * ydim);
        getc(fp);

        for (int j = 0; j < ydim; j++)
        {
            fread(image + j * xdim, 1, xdim, fp);
        }
    }

    else if (c == 2)
    {
        while ((c = fgetc(fp)) == '#')
            fgets(buf, 1024, fp);
        ungetc(c, fp);
        if (fscanf(fp, "%d%d%d", &xdim, &ydim, &maxraw) != 3)
        {
            printf("failed to read width/height/max\n");
            exit(1);
        }
        printf("Width=%d, Height=%d \nMaximum=%d,\n", xdim, ydim, maxraw);

        image = (unsigned char *)malloc(sizeof(unsigned char) * xdim * ydim);
        getc(fp);

        for (int j = 0; j < ydim; j++)
        {
            for (int i = 0; i < xdim; i++)
            {
                int val;
                fscanf(fp, "%d", &val);
                image[j * xdim + i] = val;
            }
        }
    }

    fclose(fp);
}

void WritePGM(FILE *fp)
{
    fprintf(fp, "P5\n%d %d\n%d\n", xdim, ydim, 255);
    fwrite(image, 1, xdim * ydim, fp);
    fclose(fp);
}

unsigned char bilinear_interpolation(float x, float y)
{
    int x0 = (int)floor(x);
    int x1 = x0 + 1;
    int y0 = (int)floor(y);
    int y1 = y0 + 1;

    float dx = x - x0;
    float dy = y - y0;

    // Bilinear interpolation
    float interpolated_value = (1 - dx) * (1 - dy) * image[y0 * xdim + x0] +
                                dx * (1 - dy) * image[y0 * xdim + x1] +
                                (1 - dx) * dy * image[y1 * xdim + x0] +
                                dx * dy * image[y1 * xdim + x1];

    return (unsigned char)interpolated_value;
}
