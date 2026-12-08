#include <unistd.h>
#include <stdio.h>

int main(){
    
    write(1, "Bienvenue dans le Shell ENSEA.\n",sizeof("Bienvenue dans le Shell ENSEA.\n"));
    write(1, "Pour quitter, tapez 'exit'.\n",sizeof("Pour quitter, tapez 'exit'.\n"));
    write(1,"enseash %\n",sizeof("enseash %\n"));

    return 0;
}