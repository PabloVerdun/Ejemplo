#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX 10
#define ARCHIVO_EST "estadista.txt"
#define ARCHIVO_PARTIDA "partida.dat"

typedef struct {
    char nombre[30];
    int jugadas;
    int ganadas;
    int perdidas;
    int puntaje;
} Usuario;

typedef struct {
    char tablero[MAX][MAX];
    int M;
    int N;
    int turno; // 1 humano, 2 computadora
    int enCurso;
} Juego;

Usuario usuarioActual;
Juego juego;

/* ---------- FUNCIONES UTILITARIAS ---------- */

void limpiarBuffer() {
    while(getchar() != '\n');
}

void inicializarTablero() {
    for(int i=0;i<juego.M;i++)
        for(int j=0;j<juego.M;j++)
            juego.tablero[i][j]=' ';
}

void mostrarTablero() {
    printf("\n");
    for(int i=0;i<juego.M;i++) {
        for(int j=0;j<juego.M;j++) {
            printf(" %c ", juego.tablero[i][j]);
            if(j < juego.M-1) printf("|");
        }
        printf("\n");
        if(i < juego.M-1) {
            for(int k=0;k<juego.M;k++) {
                printf("---");
                if(k < juego.M-1) printf("+");
            }
            printf("\n");
        }
    }
}

/* ---------- VERIFICAR GANADOR ---------- */

int verificarDireccion(int fila, int col, int df, int dc, char ficha) {
    int count = 0;

    for(int i=0;i<juego.N;i++) {
        int nf = fila + i*df;
        int nc = col + i*dc;

        if(nf>=0 && nf<juego.M && nc>=0 && nc<juego.M
           && juego.tablero[nf][nc]==ficha)
            count++;
        else
            break;
    }
    return count==juego.N;
}

int hayGanador(char ficha) {
    for(int i=0;i<juego.M;i++) {
        for(int j=0;j<juego.M;j++) {
            if(juego.tablero[i][j]==ficha) {
                if(verificarDireccion(i,j,0,1,ficha) ||   // horizontal
                   verificarDireccion(i,j,1,0,ficha) ||   // vertical
                   verificarDireccion(i,j,1,1,ficha) ||   // diagonal invertida
                   verificarDireccion(i,j,1,-1,ficha))    // diagonal /
                    return 1;
            }
        }
    }
    return 0;
}

int tableroLleno() {
    for(int i=0;i<juego.M;i++)
        for(int j=0;j<juego.M;j++)
            if(juego.tablero[i][j]==' ')
                return 0;
    return 1;
}

/* ---------- JUGADAS ---------- */

void jugadaHumano() {
    int f,c;
    do {
        printf("Ingrese fila y columna (0 a %d): ", juego.M-1);
        scanf("%d %d",&f,&c);
        if(f<0 || f>=juego.M || c<0 || c>=juego.M || juego.tablero[f][c]!=' ')
            printf("Movimiento invalido!\n");
    } while(f<0 || f>=juego.M || c<0 || c>=juego.M || juego.tablero[f][c]!=' ');

    juego.tablero[f][c]='A'; // Azul
}

void jugadaComputadora() {
    int f,c;
    do {
        f = rand()%juego.M;
        c = rand()%juego.M;
    } while(juego.tablero[f][c]!=' ');

    juego.tablero[f][c]='R'; // Roja
    printf("Computadora jugo en %d %d\n",f,c);
}

/* ---------- GUARDAR / CARGAR PARTIDA ---------- */

void guardarPartida() {
    FILE *f = fopen(ARCHIVO_PARTIDA,"wb");
    if(f) {
        fwrite(&juego,sizeof(Juego),1,f);
        fclose(f);
    }
}

int cargarPartida() {
    FILE *f = fopen(ARCHIVO_PARTIDA,"rb");
    if(!f) return 0;
    fread(&juego,sizeof(Juego),1,f);
    fclose(f);
    return 1;
}

/* ---------- ESTADISTICAS ---------- */

void guardarEstadisticas() {
    FILE *f = fopen(ARCHIVO_EST,"w");
    if(f) {
        fwrite(&usuarioActual,sizeof(Usuario),1,f);
        fclose(f);
    }
}

void cargarEstadisticas() {
    FILE *f = fopen(ARCHIVO_EST,"r");
    if(f) {
        fread(&usuarioActual,sizeof(Usuario),1,f);
        fclose(f);
    }
}

void mostrarEstadisticas() {
    printf("\nJugador: %s\n",usuarioActual.nombre);
    printf("Jugadas: %d\n",usuarioActual.jugadas);
    printf("Ganadas: %d\n",usuarioActual.ganadas);
    printf("Perdidas: %d\n",usuarioActual.perdidas);
    printf("Puntaje: %d\n",usuarioActual.puntaje);
}

/* ---------- JUEGO PRINCIPAL ---------- */

void jugar() {
    juego.enCurso = 1;
    inicializarTablero();
    usuarioActual.jugadas++;

    while(juego.enCurso) {
        mostrarTablero();

        if(juego.turno==1) {
            jugadaHumano();
            if(hayGanador('A')) {
                printf("GANASTE!\n");
                usuarioActual.ganadas++;
                usuarioActual.puntaje+=10;
                juego.enCurso=0;
            }
            juego.turno=2;
        }
        else {
            jugadaComputadora();
            if(hayGanador('R')) {
                printf("La computadora gano!\n");
                usuarioActual.perdidas++;
                juego.enCurso=0;
            }
            juego.turno=1;
        }

        if(tableroLleno() && juego.enCurso) {
            printf("EMPATE!\n");
            juego.enCurso=0;
        }

        guardarPartida();
    }

    guardarEstadisticas();
}

/* ---------- MENU ---------- */

void menu() {
    int op;
    do {
        printf("\n--- MENU ---\n");
        printf("1. Ver configuracion\n");
        printf("2. Ajustar tablero\n");
        printf("3. Ver estadisticas\n");
        printf("4. Mostrar puntaje\n");
        printf("5. Nueva partida\n");
        printf("6. Continuar partida\n");
        printf("7. Salir\n");
        printf("Opcion: ");
        scanf("%d",&op);

        switch(op) {
            case 1:
                printf("Tablero: %dx%d  N=%d\n",juego.M,juego.M,juego.N);
                break;
            case 2:
                printf("Ingrese M (3-10): ");
                scanf("%d",&juego.M);
                printf("Ingrese N (<=M): ");
                scanf("%d",&juego.N);
                break;
            case 3:
                mostrarEstadisticas();
                break;
            case 4:
                printf("Puntaje: %d\n",usuarioActual.puntaje);
                break;
            case 5:
                juego.turno=1;
                jugar();
                break;
            case 6:
                if(cargarPartida()) jugar();
                else printf("No hay partida guardada.\n");
                break;
        }
    } while(op!=7);
}

/* ---------- MAIN ---------- */

int main() {
    srand(time(NULL));

    printf("Ingrese nombre de usuario: ");
    scanf("%s",usuarioActual.nombre);

    cargarEstadisticas();

    juego.M=3;
    juego.N=3;
    juego.turno=1;

    menu();

    return 0;
}