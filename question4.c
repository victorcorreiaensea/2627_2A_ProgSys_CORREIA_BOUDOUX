#include <unistd.h> // Va permettre d'utiliser la focntion write avec STDOUT_FILENO
#include <stdio.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>




#define TAILLE_TABLEAU 256

int main(){
    
    
    write(STDOUT_FILENO, "Bienvenue dans le Shell ENSEA.\n",sizeof("Bienvenue dans le Shell ENSEA."));
// Ici, on affcihe le message en comptant avec sizeof(), car pb avec \0 en fin de chaine, +on met pas le \n dans le sizeof() car il compte pour 1 octet de plus
    char command_return[50] = "\0"; // Ajoute une variable correspondant au retour commande, vide en 1ere execution
    write(STDOUT_FILENO, "Pour quitter, tapez 'exit'.\n",sizeof("Pour quitter, tapez 'exit'."));
    while(1){
        char temp[100];
        temp = strncat(command_return, "enseash %", sizeof(temp); //On créer une variable temporaire pour contenir le retour commande et enseash%
        write(STDOUT_FILENO, temp, strlen(temp));
// PAs besoin de retour a la ligne, comme dans le shell l'utilisateur tape sur la meme ligne 

        char tab[TAILLE_TABLEAU]; // creation du tableau de 256 octets dans lequel l'utilisateur ecrit 
        ssize_t bytesRead = read(STDIN_FILENO, tab, sizeof(tab) - 1);
        
    //ssize_t permet de lire le nombre d'octets utilisé qu'il y a dans tab 
    // ce nombre c'est bytesRead, et sizeof(tab) -1 pour laisser le \n de fin.
    
    // Ici, on lit ce que l'utilisateur a tapé dans le shell, et on le stocke dans tab
    // exemple: je tape "ls", read reçoit "ls\n" donc dans tab, moi je dois ensuite ecrie "ls\0" dans tab 
        tab[bytesRead] = '\0'; // c'est fait 

        char *command[10]; // on met la commande dans un pointeur pour pouvoir l'utiliser dans execvp
        command[0] = tab; // on met le pointeur vers le tableau dans le pointeur de pointeursa
        command[1] = NULL; // on met NULL à la fin pour indiquer la fin du tableau

        write(STDOUT_FILENO, tab, bytesRead); 
    // on affiche ce qu'on tape pour voir si ça marche'
    // avec bytesread pour pas affcihé tout le tab qui lui est pas initialisé et est aléatoire 

        for(int i = 0; i < bytesRead; i++){
         if(tab[i] == '\n'){
              tab[i] = '\0'; // on remplace le \n par \0 pour que execvp comprenne bien la commande
            }
        }

     //ON EXECUTE MAINTENANT, POUR EVITER QUE LE SHELL SAUTE IL FAU TUN FILS 
        
        pid_t pid = fork(); // pid_t pour le pid au lieu de juste mettre int 

        void affichage_exec (int status, char *buf, double duree_exec, size_t size) {
            if (WIFEXITED(status)) {
                snprintf(buf, size, "[exit:%d|%.3fms]", WEXITSTATUS(status), duree_exec * 1000);  //cas normal, on affiche le code de retour et la durée d'exécution en millisecondes
            } else if (WIFSIGNALED(status)) {
                snprintf(buf, size, "[sign:%d|%.3fms]", WTERMSIG(status), duree_exec * 1000);  // cas anormal, on affiche le signal qui a provoqué la terminaison et la durée d'exécution en millisecondes
            } else {
                buf[0] = '\0'; // Si le processus n'a pas terminé normalement, on met une chaîne vide
            }
        }

        int start, end;
        clock_gettime(CLOCK_MONOTONIC, &start); // demarre un timer après la création du processus fils

        int status;
        waitpid(pid_t, &status, 0); 
        


        if (pid == 0){
        // donc on est dans le fils, et on execite la commande 
            write(STDOUT_FILENO, "Je suis le fils et je vais executer la commande.\n",sizeof("Je suis le fils et je vais executer la commande."));
            execvp(command[0], command);
            write(STDOUT_FILENO, "Erreur lors de l'execution de la commande.\n",sizeof("Erreur lors de l'execution de la commande."));
            exit(EXIT_FAILURE); // si execvp echoue, on quitte le fils avec EXIT_FAILURE
        }

        else{
            wait(&status); // on attend que le fils termine pour garder le shell
           //waitpid(pid, NULL, 0);
        // On attend que fils termine pour garder le shell
        }

        clock_gettime(CLOCK_MONOTONIC, &end); // arrete le timer après la fin du processus fils
        double duree_exec = (end.tv_nsec - start.tv_nsec) / 1e9; // calcule la durée d'exécution en millisecondes

        command_return = affichage_exec(status, command_return, duree_exec, sizeof(command_return)); // chaine de caractères retour commande 

    }
    return 0;

}

