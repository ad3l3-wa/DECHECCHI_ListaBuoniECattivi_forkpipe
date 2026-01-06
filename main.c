#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdlib.h>

int main(void) {
    int p1[2]; //creo il primo tubo
    int p2[2]; //creo il secondo tubo, ho messo il papa in mezzo
    if (pipe(p1) == -1 || pipe(p2) == -1) {
        perror("errore pepe");
        return 1;
    }

    int n;
    printf("inserisci numero di bambini");
    fflush(stdout); //uso questo perchè mi lanca direttamente tutto in memoria e non passsa per il buffer ecc
    scanf("%d",&n); //prendo n che dopo dovro sezionare

    pid_t pid1 = fork(); //faccio nascere la prima stanza figlio
    if (pid1 == -1) { //controllo!!!!!!!!!
        perror("errore fork");
    }

    if (pid1 == 0) {
        close(p1[0]);
        close(p2[0]);
        int bbuoni=0;
        int N;
        read(p1[0], &N, sizeof(N)); //praticamente legge dal papa il numero di bambini, RICORDATI: READ(DA CHE TUBO, COSA, SIZEOF(COSA));
        for (int i = 0; i < N; i++) {
            if (i%2==1) {
                bbuoni += 1;
            }
        }
        write(p2[1], &bbuoni, sizeof(bbuoni)); //cosi mando al papa babbo natale il mio risultato di bambini buoni
        close(p1[0]);
        close(p2[1]);
        return 0;
    }

    pid_t pid2=fork(); //creo il secondo figlio
    if (pid2 == -1) {
        perror("errore fork");
        return 1;
    }
    if (pid2 == 0) {
        int bcattivi=0;
        int N;
        read(p1[0], &N, sizeof(N)); //idem dell'altro
        for (int i = 0; i < N; i++) {
            if (i%2==0) {
                bcattivi += 1;
            }
        }
        write(p2[1], &bcattivi, sizeof(bcattivi)); //cosi mando al papa babbo natale il mio risultato di bambini buoni
        close(p1[0]);
        close(p2[1]);
        return 0;
    }

    close(p1[0]); //il papà scrive ma non legge su p1
    close(p2[1]); // il papa legge ma non scrive nel p2
    write(p1[1], &n, sizeof(n)); //inserisco la prima pallina nel primo tubo quindi scrivo al primo elfo
    write(p1[1], &n, sizeof(n));  //inserisco la seconda pallina nel secondo tubo quindi scrivo al primo elfo
    close(p1[1]);

    int x, y;
    read(p2[0], &x, sizeof(x)); //faccio leggere da elfo il resultato
    read(p2[0], &y, sizeof(y)); // idem ma con elfo 2
    close(p2[0]);

    wait(NULL);
    wait(NULL);

    printf("quest'anno ci sono %d bambini buoni e %d bambini cattivi p!\n", x, y);

    return 0;
}