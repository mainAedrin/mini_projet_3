#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

#define max(a,b) ((a) > (b) ? (a) : (b))

typedef struct{
    //Palette de couleurs
    unsigned char red;
    unsigned char green;
    unsigned char blue;
}color;

// Définition de la structure picture.
typedef struct{
    unsigned int width;
    unsigned int height;
    color *pixels;
}picture;

picture new_pic(int width, int height);
void save_picture(picture *p, char filePath[30]);
void set_pixel(picture *p, unsigned int x, unsigned int y, color *COLOR);
void draw_line(picture *p, unsigned int x1, unsigned int y1, unsigned int x2, unsigned int y2, color *COLOR);
void sierpinski(picture *p, double x, double y, double size, color *COLOR);
void sierpinski_div(picture *p, double x, double y, double size, color *COLOR);
void sierpinski_triangle(picture *p, double x, double y, double size, color *COLOR);
void sierpinski_square(picture *p, double x, double y, double size, color *COLOR);


