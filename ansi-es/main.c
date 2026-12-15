#include <stdio.h>
#include <unistd.h>
#include <math.h>

int main()
{
    int scale = 4;
    int width = 20*scale;
    int height = 10*scale;

    float angle = 0.0;

    printf("\033[2J"); 
    for (;;) {
        printf("\033[H");  

        float step = 2*M_PI/3;

        float x1 = cosf(angle + step*0)*width *0.5 + width*0.5;
        float y1 = sinf(angle + step*0)*height*0.5 + height*0.5;
        float x2 = cosf(angle + step*1)*width *0.5 + width*0.5;
        float y2 = sinf(angle + step*1)*height*0.5 + height*0.5;
        float x3 = cosf(angle + step*2)*width *0.5 + width*0.5;
        float y3 = sinf(angle + step*2)*height*0.5 + height*0.5;

        int r1 = 255, g1 = 0,   b1 = 0;
        int r2 = 0,   g2 = 255, b2 = 0;
        int r3 = 0,   g3 = 0,   b3 = 255;
        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                float detA = (x1 - x3)*(y2 - y3) - (x2 - x3)*(y1 - y3);
                float u1 = (y2 - y3)*(x - x3)/detA - (x2 - x3)*(y - y3)/detA;
                float u2 = (x1 - x3)*(y - y3)/detA - (y1 - y3)*(x - x3)/detA;
                float u3 = 1 - u1 - u2;
                if (!(0 <= u1 && u1 <= 1.0 && 0 <= u2 && u2 <= 1.0 && 0 <= u3 && u3 <= 1.0)) {
                    printf(" ");
                    continue;
                }
                int r = sqrtf(u1*(r1*r1) + u2*(r2*r2) + u3*(r3*r3));
                int g = sqrtf(u1*(g1*g1) + u2*(g2*g2) + u3*(g3*g3));
                int b = sqrtf(u1*(b1*b1) + u2*(b2*b2) + u3*(b3*b3));
                printf("\033[38;2;%d;%d;%dm█", r, g, b);
            }
            printf("\n");
        }
        printf("\033[0m");
        fflush(stdout);

        angle += 0.01;
        usleep(16*1000);
    }
    return 0;
}