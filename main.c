#include "utils.h"

int main(void){

    unsigned int width = 400;
    unsigned int height = 400;

    char filePath[30];

    picture p;

    // Gestion de la couleur noir.
    color black;
    black.red = 0;
    black.green = 0;
    black.blue = 0;
    
    // Gestion de la couleur blanche.
    color white;
    white.red = 255;    
    white.green = 255;    
    white.blue = 255;

    // Gestion de la couleur rouge.
    color red;
    red.red = 255;
    red.green = 0;
    red.blue = 0;

    // Gestion de la couleur verte.
    color green;
    green.red = 0;
    green.green = 255;
    green.blue = 0;

    // Gestion de la couleur jaune.
    color yellow;
    yellow.red = 255;
    yellow.green = 255;
    yellow.blue = 0;

    // Gestion de la couleur bleue.
    color blue;
    blue.red = 0;
    blue.green = 0;
    blue.blue = 255;

    // Gestion de la couleur violette.
    color purple;
    purple.red = 255;
    purple.green = 0;
    purple.blue = 255;

    // Gestion de la couleur cyan.
    color light_blue;
    light_blue.red = 0;
    light_blue.green = 255;
    light_blue.blue = 255;

    unsigned char running = 1;
    do{
        int choix = 0;

        printf("\n---MENU D'IMPRESSION D'IMAGE---\n");
        printf("1. Test de la fonction drawline\n");
        printf("2. Traçage du premier triangle\n");
        printf("3. Sierpinski - Triangles\n");
        printf("4. Sierpinski - Carrés\n");
        printf("0. Stopper le programme\n");
        printf("Votre choix : ");
        scanf("%d", &choix);

        switch(choix) {
            case 1:
                printf("Lancement du test drawline...\n");
                p = new_pic(width, height);
                sprintf(filePath, "images/test_drawline.ppm");

                // Coloration du fond en blanc.
                for(int x = 0; x < width; x++){
                    for(int y = 0; y < height; y++){
                        set_pixel(&p, x, y, &white);
                    }
                }

                // Test de la fontion drawline.
                draw_line(&p, 50, 50, 50, 200, &green);
                draw_line(&p, 200, 50, 200, 200, &green);
                draw_line(&p, 50, 50, 200, 50, &purple);
                draw_line(&p, 50, 200, 200, 200, &purple);
                draw_line(&p, 50, 50, 200, 200, &red);
                draw_line(&p, 50, 200, 200, 50, &blue);

                //Ecriture de l'image sur le fichier associé.
                save_picture(&p, filePath);

                free(p.pixels);
                break; 
            case 2:
                printf("Traçage du triangle...\n");
                p = new_pic(width, height);
                sprintf(filePath, "images/first_triangle.ppm");
                // Coloration du fond en blanc.
                for(int x = 0; x < width; x++){
                    for(int y = 0; y < height; y++){
                        set_pixel(&p, x, y, &white);
                    }
                }

                sierpinski(&p, 0, 349, 400, &red);

                //Ecriture de l'image sur le fichier associé.
                save_picture(&p, filePath);

                free(p.pixels);
                break;
            case 3:
                printf("Sierpinski Triangles...\n");
                p = new_pic(width, height);
                sprintf(filePath, "images/Sierpinski_Triangles.ppm");

                // Coloration du fond en blanc.
                for(int x = 0; x < width; x++){
                    for(int y = 0; y < height; y++){
                        set_pixel(&p, x, y, &white);
                    }
                }

                // Sierpinski pour tracer des triangles.
                sierpinski_triangle(&p, 0, 349, 400, &red);

                //Ecriture de l'image sur le fichier associé.
                save_picture(&p, filePath);

                free(p.pixels);
                break;
            case 4:
                printf("Sierpinski Carrés...\n");
                p = new_pic(width, height);
                sprintf(filePath, "images/Sierpinski_Squares.ppm");

                // Coloration du fond en blanc.
                for(int x = 0; x < width; x++){
                        for(int y = 0; y < height; y++){
                            set_pixel(&p, x, y, &white);
                        }
                    }

                // Sierpinski pour tracer des carrés.
                sierpinski_square(&p, 50, 50, 300, &red);

                //Ecriture de l'image sur le fichier associé.
                save_picture(&p, filePath);

                free(p.pixels);
                break;
            case 0:
                printf("Au revoir !\n");
                running = 0; 
                break;
            default:
                printf("Choix invalide, veuillez recommencer.\n");
                break;
        }

    }while (running == 1);
    
    return 0;
}