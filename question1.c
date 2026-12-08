#include <unistd.h> // Va permettre d'utiliser la focntion write avec STDOUT_FILENO
#include <stdio.h>

int main(){
    
    
    write(STDOUT_FILENO, "Bienvenue dans le Shell ENSEA.\n",sizeof("Bienvenue dans le Shell ENSEA."));
// Ici, on affcihe le message en comptant avec sizeof(), car pb avec \0 en fin de chaine, +on met pas le \n dans le sizeof() car il compte pour 1 octet de plus

    write(STDOUT_FILENO, "Pour quitter, tapez 'exit'.\n",sizeof("Pour quitter, tapez 'exit'."));
    write(STDOUT_FILENO,"enseash %",sizeof("enseash %"));
// Pas besoin de retour a la ligne, comme dans le shell l'utilisateur tape sur la meme ligne 

    printf("hello");
    printf("hello");
   

    return 0;
}

