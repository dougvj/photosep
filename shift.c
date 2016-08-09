#include <stdio.h>
#include <stdlib.h>


void generateBmp(const char* filename, char* img, int x, int y) {
    int w = x;
    int h = y;
    //Adapted From http://stackoverflow.com/questions/2654480/writing-bmp-image-in-pure-c-c-without-other-libraries
    FILE *f;
    int filesize = 54 + 3*w*h;  //w is your image width, h is image height, both int

    unsigned char bmpfileheader[14] = {'B','M', 0,0,0,0, 0,0, 0,0, 54,0,0,0};
    unsigned char bmpinfoheader[40] = {40,0,0,0, 0,0,0,0, 0,0,0,0, 1,0, 24,0};
    unsigned char bmppad[3] = {0,0,0};

    bmpfileheader[ 2] = (unsigned char)(filesize    );
    bmpfileheader[ 3] = (unsigned char)(filesize>> 8);
    bmpfileheader[ 4] = (unsigned char)(filesize>>16);
    bmpfileheader[ 5] = (unsigned char)(filesize>>24);

    bmpinfoheader[ 4] = (unsigned char)(       w    );
    bmpinfoheader[ 5] = (unsigned char)(       w>> 8);
    bmpinfoheader[ 6] = (unsigned char)(       w>>16);
    bmpinfoheader[ 7] = (unsigned char)(       w>>24);
    bmpinfoheader[ 8] = (unsigned char)(       h    );
    bmpinfoheader[ 9] = (unsigned char)(       h>> 8);
    bmpinfoheader[10] = (unsigned char)(       h>>16);
    bmpinfoheader[11] = (unsigned char)(       h>>24);

    f = fopen(filename,"wb");
    fwrite(bmpfileheader,1,14,f);
    fwrite(bmpinfoheader,1,40,f);
    for(int i=h-1; i>=0; i--)
    {
        fwrite(img+(w*(h-i-1)*3),3,w,f);
        fwrite(bmppad,1,(4-(w*3)%4)%4,f);
    }
    fclose(f);
}




unsigned char* readBmp(char* filename, int* w, int* h)
{
    int i;
    FILE* f = fopen(filename, "rb");
    unsigned char info[54];
    fread(info, sizeof(unsigned char), 54, f); // read the 54-byte header

    // extract image height and width from header
    int width = *(int*)&info[18];
    int height = *(int*)&info[22];

    int size = 3 * width * height;
    unsigned char* data = malloc(sizeof(unsigned char) * size); // allocate 3 bytes per pixel
    fread(data, sizeof(unsigned char), size, f); // read the rest of the data at once
    fclose(f);

    *w = width;
    *h = height;
    return data;
}

char* data;
int xsize, ysize;

typedef struct rgb_t {
    unsigned char r,g,b;
} rgb;

rgb readPixel(long x, long y) {
    long offset = (y * xsize + x) * 3;
    rgb r;
    r.r = data[offset + 2];
    r.g = data[offset + 1];
    r.b = data[offset + 0];
    return r;
}

void writePixel(long x, long y, rgb p) {
    long offset = (y * xsize +  x) * 3;
    data[offset + 2] = p.r;
    data[offset + 1] = p.g;
    data[offset + 0] = p.b;
}


int main(int argc, char** argv) {
    if (argc != 2) {
        printf("Invalid arguments");
        exit(1);
    }
    data = readBmp(argv[1], &xsize, &ysize);

    for (int j = 0; j < ysize; j++) {
        rgb pix[28];
        for (int i = 0; i < xsize; i++) {
            rgb p;
            if (i < 28) {
                pix[i] = readPixel(i, j);
            }
            if (i >= (xsize - 28))
                p = pix[i - (xsize - 28)];
            else
                p = readPixel(i + 28, j);
            writePixel(i, j, p);
        }
    }
    generateBmp(argv[1], data, xsize, ysize);

}
