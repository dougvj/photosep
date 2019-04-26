#ifndef BMP_H
#define BMP_H
#include <stdio.h>
#include <stdlib.h>

void generateBmp(const char* filename, char* img, int x, int y) {
    int w = x;
    int h = y;
    //Adapted From http://stackoverflow.com/questions/2654480/writing-bmp-image-in-pure-c-c-without-other-libraries
    FILE *f;
    int padding = (4-(w*3)%4)%4;
    int filesize = 54 + 3*w*h + padding * h;  //w is your image width, h is image height, both int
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
        fwrite(bmppad,1,padding,f);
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
    int offset = *(int*)&info[10];
    int offset_diff = offset - 54;
    int padding = (4-(width*3)%4)%4;
    unsigned char bmppad[3];
    int size = 3 * width * height;
    unsigned char* data = malloc(sizeof(unsigned char) * size); // allocate 3 bytes per pixel
    unsigned char* d = data;
    if (offset_diff > 0)
        fread(data, sizeof(unsigned char), offset_diff, f);
    for (int i = 0; i < height; i++) {
        fread(d, sizeof(unsigned char), width * 3, f);
        d+=width * 3;
        fread(bmppad, sizeof(unsigned char), padding, f);
    }
    fclose(f);

    *w = width;
    *h = height;
    return data;
}

#endif
