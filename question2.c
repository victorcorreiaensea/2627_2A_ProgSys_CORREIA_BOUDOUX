#include <unistd.h> // Va permettre d'utiliser la focntion write avec STDOUT_FILENO
#include <stdio.h>
#include <sys/wait.h>
#include <stdlib.h>



#define TAILLE_TABLEAU 256

int main(){
    
    
    write(STDOUT_FILENO, "Bienvenue dans le Shell ENSEA.\n",sizeof("Bienvenue dans le Shell ENSEA."));
// Ici, on affcihe le message en comptant avec sizeof(), car pb avec \0 en fin de chaine, +on met pas le \n dans le sizeof() car il compte pour 1 octet de plus

    write(STDOUT_FILENO, "Pour quitter, tapez 'exit'.\n",sizeof("Pour quitter, tapez 'exit'."));
    write(STDOUT_FILENO,"enseash %",sizeof("enseash %"));
// PAs besoin de retour a la ligne, comme dans le shell l'utilisateur tape sur la meme ligne 

    char tab[TAILLE_TABLEAU]; // creation du tableau de 256 octets dans lequel l'utilisateur ecrit 
    ssize_t bytesRead = read(STDIN_FILENO, tab, sizeof(tab) - 1);
    //ssize_t permet de lire le nombre d'octets utilisé qu'il y a dans tab 
    // ce nombre c'est bytesRead, et sizeof(tab) -1 pour laisser le \n de fin.
    
    // Ici, on lit ce que l'utilisateur a tapé dans le shell, et on le stocke dans tab
    // exemple: je tape "ls", read reçoit "ls\n" donc dans tab, moi je dois ensuite ecrie "ls\0" dans tab 
    tab[bytesRead] = '\0'; // c'est fait 

    write(STDOUT_FILENO, tab, bytesRead); 
    // on affiche ce qu'on tape pour voir si ça marche'
    // avec bytesread pour pas affcihé tout le tab qui lui est pas initialisé et est aléatoire 

    //ON EXECUTE MAINTENANT, POUR EVITER QUE LE SHELL SAUTE IL FAU TUN FILS 
    pid_t pid = fork(); // pid_t pour le pid au lieu de juste mettre int 

    if (pid == 0){
        // donc on est dans le fils, et on execite la commande 
        execlp(tab, tab, (char *)NULL);
        exit(1);
    }

    else{
        waitpid(pid, NULL, 0);
        // On attend que fils termine pour garder le shell
    }
    return 0;


}

