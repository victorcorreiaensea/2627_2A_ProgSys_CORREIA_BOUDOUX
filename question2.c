#include <unistd.h> // Va permettre d'utiliser la focntion write avec STDOUT_FILENO
#include <stdio.h>


#define TAILLE_TABLEAU 256

int main(){
    
    
    write(STDOUT_FILENO, "Bienvenue dans le Shell ENSEA.\n",sizeof("Bienvenue dans le Shell ENSEA."));
// Ici, on affcihe le message en comptant avec sizeof(), car pb avec \0 en fin de chaine, +on met pas le \n dans le sizeof() car il compte pour 1 octet de plus

    write(STDOUT_FILENO, "Pour quitter, tapez 'exit'.\n",sizeof("Pour quitter, tapez 'exit'."));
    write(STDOUT_FILENO,"enseash %",sizeof("enseash %"));
// PAs besoin de retour a la ligne, comme dans le shell l'utilisateur tape sur la meme ligne 

    char tab[TAILLE_TABLEAU]; // creation du tableau de 256 octets dans lequel l'utilisateur ecrit 
    read(STDIN_FILENO, tab, sizeof(tab));
    // Ici, on lit ce que l'utilisateur a tapé dans le shell, et on le stocke dans tab
    // exemple: je tape "ls", read reçoit "ls\n" donc dans tab, moi je dois ensuite ecrie "ls\0" dans tab 
    tab[sizeof(tab)-1] = '\0'; // c'est fait 

    write(STDOUT_FILENO, tab, sizeof(tab)); 
    // on affiche ce qu'on tape pour voir si ça marche'





return 0;


}

