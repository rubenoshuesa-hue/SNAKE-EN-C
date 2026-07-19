#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>   
#include <time.h>      
#include <termios.h>   
#include <fcntl.h>     

#define ANCHO 20
#define ALTO 20

int juegoTerminado;
int x, y;
int frutaX, frutaY;
int puntuacion;

int cuerpoX[100], cuerpoY[100];
int tamanoCuerpo;

enum Direccion { STOP = 0, IZQUIERDA, DERECHA, ARRIBA, ABAJO };
enum Direccion dir;

int linux_kbhit(void) {
    struct termios oldt, newt;
    int ch;
    int oldf;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void inicializar() {
    juegoTerminado = 0;
    dir = STOP;      
    x = ANCHO / 2;  
    y = ALTO / 2;   
    
    srand(time(NULL)); 
    frutaX = rand() % (ANCHO - 2) + 1;
    frutaY = rand() % (ALTO - 2) + 1;
    puntuacion = 0;
    tamanoCuerpo = 0; 
}

void dibujarTablero() {
    printf("\033[H\033[J"); 

    for (int i = 0; i < ALTO; i++) {
        for (int j = 0; j < ANCHO; j++) {
            if (i == 0 || i == ALTO - 1 || j == 0 || j == ANCHO - 1) {
                printf("#");
            } 
            else if (i == y && j == x) {
                printf("O");
            } 
            else if (i == frutaY && j == frutaX) {
                printf("*"); 
            }
            else {
                int esCuerpo = 0;
                for (int k = 0; k < tamanoCuerpo; k++) {
                    if (cuerpoX[k] == j && cuerpoY[k] == i) {
                        printf("o");
                        esCuerpo = 1;
                        break;
                    }
                }
                if (!esCuerpo) {
                    printf(" ");
                }
            }
        }
        printf("\n");
    }
    printf("Puntuacion: %d\n", puntuacion);
    printf("Presiona X para salir\n");
}

void leerTeclado() {
    if (linux_kbhit()) {
        switch (getchar()) {
            case 'a': if (dir != DERECHA)   dir = IZQUIERDA; break;
            case 'd': if (dir != IZQUIERDA) dir = DERECHA;   break;
            case 'w': if (dir != ABAJO)     dir = ARRIBA;    break;
            case 's': if (dir != ARRIBA)    dir = ABAJO;     break;
            case 'x': juegoTerminado = 1; break; 
        }
    }
}

void actualizarLogica() {
    int prevX = cuerpoX[0];
    int prevY = cuerpoY[0];
    int prev2X, prev2Y;
    cuerpoX[0] = x;
    cuerpoY[0] = y;
    for (int i = 1; i < tamanoCuerpo; i++) {
        prev2X = cuerpoX[i];
        prev2Y = cuerpoY[i];
        cuerpoX[i] = prevX;
        cuerpoY[i] = prevY;
        prevX = prev2X;
        prevY = prev2Y;
    }

    switch (dir) {
        case IZQUIERDA: x--; break;
        case DERECHA:   x++; break;
        case ARRIBA:    y--; break;
        case ABAJO:     y++; break;
        default: break;
    }

    if (x >= ANCHO - 1 || x <= 0 || y >= ALTO - 1 || y <= 0) {
        juegoTerminado = 1;
    }
    for (int i = 0; i < tamanoCuerpo; i++) {
        if (cuerpoX[i] == x && cuerpoY[i] == y) {
            juegoTerminado = 1;
        }
    }

    if (x == frutaX && y == frutaY) {
        puntuacion += 10; 
        tamanoCuerpo++;
        frutaX = rand() % (ANCHO - 2) + 1;
        frutaY = rand() % (ALTO - 2) + 1;
    }
}

void mostrarMenuFin() {
    printf("\033[H\033[J");

    printf("=================================\n");
    printf("          ¡GAME OVER!            \n");
    printf("=================================\n\n");
    printf("  Tu puntuacion final ha sido: %d\n\n", puntuacion);
    printf("=================================\n");
    printf("  [R] Volver a jugar\n");
    printf("  [X] Salir al escritorio\n");
    printf("=================================\n");

    int opcionValida = 0;
    while (!opcionValida) {
        if (linux_kbhit()) {
            char tecla = getchar();
            if (tecla == 'r' || tecla == 'R') {
                opcionValida = 1;
            }
            else if (tecla == 'x' || tecla == 'X') {
                exit(0);
            }
        }
        usleep(50000);
    }
}

int main() {
    while (1) {
        inicializar();

        while (!juegoTerminado) {
            dibujarTablero();
            leerTeclado();
            actualizarLogica();
            usleep(100000);
        }
        mostrarMenuFin();
    }
    return 0;
}