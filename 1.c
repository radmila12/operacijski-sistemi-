#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <math.h>

int trenutni_broj = 0;

// Funkcija za obradu signala
void obradi_signal(int sig) {
    if (sig == SIGUSR1) {p} 
    else if (sig == SIGTERM) {
        printf("\n[SIGTERM] Primljen signal za kraj. Spremanje statusa...\n");
        FILE *f_status = fopen("status.txt", "w");
        if (f_status) {
            fprintf(f_status, "%d", trenutni_broj);
            fclose(f_status);
        }
        exit(0);
    }
}

int main() {
    // Registracija signala
    signal(SIGUSR1, obradi_signal);
    signal(SIGTERM, obradi_signal);

    int status;
    FILE *f_status = fopen("status.txt", "r");
    
    if (f_status == NULL) {
        printf("Greška: Datoteke moraju biti ručno kreirane (status.txt i obrada.txt).\n");
        return 1;
    }
    fscanf(f_status, "%d", &status);
    fclose(f_status);

    if (status > 0) {
        trenutni_broj = status;
        printf("Nastavljam od broja: %d\n", trenutni_broj);
    } else {
        // Oporavak ako je status 0 (analiza obrada.txt)
        printf("Detektiran nepravilan prekid. Analiziram obrada.txt...\n");
        FILE *f_obrada = fopen("obrada.txt", "r");
        int zadnji_kvadrat = 0, privremeni;
        while (fscanf(f_obrada, "%d", &privremeni) != EOF) {
            zadnji_kvadrat = privremeni;
        }
        fclose(f_obrada);
        trenutni_broj = (int)sqrt(zadnji_kvadrat);
        printf("Oporavak uspješan. Nastavljam od: %d\n", trenutni_broj);
    }

    // Postavi status na 0 (obrada u tijeku)
    f_status = fopen("status.txt", "w");
    fprintf(f_status, "0");
    fclose(f_status);

    // Glavna petlja simulacije servisa
    while (1) {
        trenutni_broj++;
        int kvadrat = trenutni_broj * trenutni_broj;

        // Upis u obrada.txt (open-write-close metoda)
        FILE *f_obrada = fopen("obrada.txt", "a");
        if (f_obrada) {
            fprintf(f_obrada, "%d\n", kvadrat);
            fclose(f_obrada);
        }

        printf("Obrađeno: %d -> %d\n", trenutni_broj, kvadrat);
        
        sleep(5); // Usporavanje rada
    }

    return 0;
}