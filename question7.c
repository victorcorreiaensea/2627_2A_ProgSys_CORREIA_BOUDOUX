#include <unistd.h> // focntion write avec STDOUT_FILENO
#include <stdio.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>

#define TAILLE_TABLEAU 256

int main(){
        
    write(STDOUT_FILENO, "Bienvenue dans le Shell ENSEA.\n",sizeof("Bienvenue dans le Shell ENSEA."));
// Ici, on affcihe le message en comptant avec sizeof(), car pb avec \0 en fin de chaine, +on met pas le \n dans le sizeof() car il compte pour 1 octet de plus

    write(STDOUT_FILENO, "Pour quitter, tapez 'exit'.\n",sizeof("Pour quitter, tapez 'exit'."));
    while(1){
        write(STDOUT_FILENO,"enseash %",sizeof("enseash %"));
// PAs besoin de retour a la ligne, comme dans le shell l'utilisateur tape sur la meme ligne 

        char tab[TAILLE_TABLEAU]; // creation du tableau de 256 octets dans lequel l'utilisateur ecrit 
        ssize_t bytesRead = read(STDIN_FILENO, tab, sizeof(tab) - 1);
    //ssize_t permet de lire le nombre d'octets utilisé qu'il y a dans tab 
    // ce nombre c'est bytesRead, et sizeof(tab) -1 pour laisser le \n de fin.
    
    // Ici, on lit ce que l'utilisateur a tapé dans le shell, et on le stocke dans tab
    // exemple: je tape "ls", read reçoit "ls\n" donc dans tab, moi je dois ensuite ecrie "ls\0" dans tab 
        
    
        if (bytesRead == 0){
            write(STDOUT_FILENO,"Bye Bye...\n",sizeof("Bye Bye..."));
            break; 
        }
        tab[bytesRead] = '\0'; // c'est fait );

        for(int i = 0; i < bytesRead; i++){
         if(tab[i] == '\n'){
              tab[i] = '\0'; // on remplace le \n par \0 pour que execvp comprenne bien la commande
            }
        }

        int sortie = strncmp(tab,"exit\0", 5); //comparaison avec utilisateur pour exit
        if (sortie ==0){
            write(STDOUT_FILENO,"Bye Bye...\n",sizeof("Bye Bye..."));
            break;
        }

        char *tabcomplex;
        char *complex =strtok_r(tab, " ", &tabcomplex);
        // on creer complex pointeur vers le premier mot de tab
        // ensuite tabcomplex va pointer sur le reste
        int i = 0;
        char *command[10];


        while (complex!= NULL){//on vide a chaque fois complex, null quand plus rien dans tabcomplex 
            //write(STDOUT_FILENO,complex, strlen(complex));
            //write(STDOUT_FILENO,"\n", 1);
            command[i] = complex; 
                for (int j=0, k=0; j<strlen(command[i]); j++){
                    if (command[i][j] == '>'){
                        write(STDOUT_FILENO, "> détectée.\n", sizeof("> détectée."));
                        /*
                        command[i][j] = '\0';
                        char *filename = &command[i][j+1];
                        int fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
                        dup2(fd, STDOUT_FILENO);
                        close(fd);
                        break;
                        */
                    }
                }
            i+=1;
            complex = strtok_r(NULL, " ", &tabcomplex);//NULL pour vider tabcomplex 
        }

        command[i] = NULL; // on met NULL, pour la fin du tab      
        

        
/*
        char *command[10]; // on met la commande dans un pointeur pour pouvoir l'utiliser dans execvp
        command[0] = tab; // on met le pointeur vers le tableau dans le pointeur de pointeursa
        command[1] = NULL; // on met NULL à la fin pour indiquer la fin du tableau
*/
        //write(STDOUT_FILENO, tab, bytesRead); 
    // on affiche ce qu'on tape pour voir si ça marche'
    // avec bytesread pour pas affcihé tout le tab qui lui est pas initialisé et est aléatoire 

        

     //ON EXECUTE MAINTENANT, POUR EVITER QUE LE SHELL SAUTE IL FAU TUN FILS 
        pid_t pid = fork(); // pid_t pour le pid au lieu de juste mettre int 

        if (pid == 0){
        // donc on est dans le fils, et on execite la commande 
            //write(STDOUT_FILENO, "Je suis le fils et je vais executer la commande.\n",sizeof("Je suis le fils et je vais executer la commande."));
            execvp(command[0], command);
            write(STDOUT_FILENO, "Erreur lors de l'execution de la commande.\n",sizeof("Erreur lors de l'execution de la commande."));
            exit(EXIT_FAILURE); // si execvp echoue, on quitte le fils avec EXIT_FAILURE
        }

        else{
            int status;
            wait(&status); // on attend que le fils termine pour garder le shell
           //waitpid(pid, NULL, 0);
        // On attend que fils termine pour garder le shell
        }
    }
    return 0;
}

