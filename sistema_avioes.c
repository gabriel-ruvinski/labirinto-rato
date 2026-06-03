#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <conio.h>

// =============
// === MENUS ===
// =============

void menuFilas() {
    gotoxy(20,0);
    printf("===== FILA DECOLAGEM =====");
    
    gotoxy(40,0);
    printf("======= FILA POUSO =======");
}

void menuPrincipal() {
    int op;

    printf("===== MENU ======\n\n");
    printf("1. Autorizar decolagem\n");
    printf("2. Autorizar pouso\n");
    printf("3. Adicionar aviao na fila de decolagem\n");
    printf("4. Adicionar aviao na fila de pouso\n");
    printf("O que deseja fazer?\n");
    printf("-> ");
    scanf("%d", &op);

    switch (op) {
        case 1:
            // autorizarDecolagem
            break;
        case 2:
            // autorizarPouso
            break;
        case 3:
            // adicionarDecolagem
            break;
        case 4:
            // adicionarPouso
            break;
        default:
            printf("Opcao invalida!!");
    }

}

int main() {
    menuPrincipal();

    return 0;
}