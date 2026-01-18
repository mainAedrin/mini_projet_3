#include "utils.h"

picture new_pic(int width, int height){
    picture p;

    p.width = width;
    p.height = height;
    p.pixels = (color*)malloc((width*height) * sizeof(color));

    return p;
}

void save_picture(picture *p, char filePath[30]){

    FILE * file = fopen(filePath, "wb");
    if (file == NULL) return;

    // Format d'en-tête
    fprintf(file, "P6\n%d %d\n255\n", p->width, p->height);

    for(int i = 0; i < (p->width * p->height); i++){
        fputc(p->pixels[i].red, file); // R
        fputc(p->pixels[i].green, file); // G
        fputc(p->pixels[i].blue, file); // B
    }
}

void set_pixel(picture *p, unsigned int x, unsigned int y, color *COLOR){

    if (x < p->width && y < p->height) {
        int index = (y * p->width) + x;
        
        p->pixels[index] = *COLOR;

        //p->pixels[index].red = COLOR->red;
        //p->pixels[index].green = COLOR->green;
        //p->pixels[index].blue = COLOR->blue;

        // printf("Pixel (%d,%d) trouvé, la couleur (%d,%d,%d) est appliquée.\n", x, y, COLOR->red, COLOR->green, COLOR->blue);
    
    }else printf("Pixel hors des dimensions.\n");
}
void draw_line(picture *p, unsigned int x1, unsigned int y1, unsigned int x2, unsigned int y2, color *COLOR){
    
    int dx = (int)x2 - (int)x1;
    int dy = (int)y2 - (int)y1;

    int n = max(abs(dx), abs(dy)) + 1;

    for(int i = 0; i < n; i++){
        int x, y;

        if(n > 1){
            x = (int)(x1 + (float)i * dx / (float)(n - 1) + 0.5f);
            y = (int)(y1 + (float)i * dy / (float)(n - 1) + 0.5f);
        } else {
            x = x1;
            y = y1;
        }
        set_pixel(p, x, y, COLOR);
    }
}
void sierpinski(picture *p, double x, double y, double size, color *COLOR){
    
    // Calcul des coordonées des autres sommets.

    // Sommet 2.
    double x_s2 = x + size-1;
    double y_s2 = y;

    // Sommet 3.
    double x_s3 = x + size/2;
    double y_s3 = y - size*sqrt(3)/2;

    // On trace les lignes du triangle.
    draw_line(p, x, y, x_s2, y_s2, COLOR);
    draw_line(p, x_s2, y_s2, x_s3, y_s3, COLOR);
    draw_line(p, x_s3, y_s3, x, y, COLOR);
}

void sierpinski_div(picture *p, double x, double y, double size, color *COLOR){
    
    if(size < 300){
        printf("La taille demandée est inférieure à 300, utilisation de la fonction sierpinski classique.\n");
        sierpinski(p, x, y, size, COLOR);
    }else{
        printf("La taille demandée est suppérieure à 300, utilisation de la fonction sierpinski récursive.\n");
        // Triangle en bas a gauche.
        sierpinski(p, x, y, size/2.0, COLOR);
        
        // Triangle ne bas à droite.
        sierpinski(p, x+size/2.0, y, size/2.0, COLOR);

        // Triangle en haut au milieu.
        sierpinski(p, x+size/4.0, y - (size*sqrt(3))/4.0, size/2.0, COLOR);
    }
    
}

void sierpinski_triangle(picture *p, double x, double y, double size, color *COLOR) {
    // Condition d'arrêt
    if (size >= 10) {
        // On prépare la couleur
        color N_COLOR = *COLOR;
        N_COLOR.red   = COLOR->red   * 0.8;
        N_COLOR.green = COLOR->green * 0.8;
        N_COLOR.blue  = COLOR->blue  * 0.8;

        // Triangle en bas à gauche
        sierpinski_triangle(p, x, y, size / 2.0, &N_COLOR);
        
        // Triangle en bas à droite
        sierpinski_triangle(p, x + size / 2.0, y, size / 2.0, &N_COLOR);

        // Triangle en haut au milieu
        sierpinski_triangle(p, x + size / 4.0, y - (size * sqrt(3)) / 4.0, size / 2.0, &N_COLOR);
    }

    double x_s2 = x + size - 1;
    double y_s2 = y;
    double x_s3 = x + size / 2.0;
    double y_s3 = y - (size * sqrt(3)) / 2.0;

    draw_line(p, x, y, x_s2, y_s2, COLOR);
    draw_line(p, x_s2, y_s2, x_s3, y_s3, COLOR);
    draw_line(p, x_s3, y_s3, x, y, COLOR);
}

void sierpinski_square(picture *p, double x, double y, double size, color *COLOR) {
    // Condition d'arrêt
    if (size >= 10) {
        // On prépare la couleur
        color N_COLOR = *COLOR;
        N_COLOR.red   = COLOR->red   * 0.8;
        N_COLOR.green = COLOR->green * 0.8;
        N_COLOR.blue  = COLOR->blue  * 0.8;

        // Carré en haut à gauche
        sierpinski_square(p, x, y, size / 2.0, &N_COLOR);
        
        // Carré en haut à droite
        sierpinski_square(p, x + size / 2.0, y, size / 2.0, &N_COLOR);

        // Carré en bas à droite
        sierpinski_square(p, x + size / 2.0, y + size / 2.0, size / 2.0, &N_COLOR);

        // Carré en bas à gauche
        sierpinski_square(p, x, y + size / 2.0, size / 2.0, &N_COLOR);
    }

    double x_s2 = x + size;
    double y_s2 = y;
    double x_s3 = x_s2;
    double y_s3 = y + size;
    double x_s4 = x_s3 - size;
    double y_s4 = y_s3;

    draw_line(p, x, y, x_s2, y_s2, COLOR);
    draw_line(p, x_s2, y_s2, x_s3, y_s3, COLOR);
    draw_line(p, x_s3, y_s3, x_s4, y_s4, COLOR);
    draw_line(p, x_s4, y_s4, x, y, COLOR);
}

