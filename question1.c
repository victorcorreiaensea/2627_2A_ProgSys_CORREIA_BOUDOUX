#include <unistd.h>
#include <stdio.h>

int main(){
    
    write(STDOUT_FILENO, "Bienvenue dans le Shell ENSEA.\n",sizeof("Bienvenue dans le Shell ENSEA."));
    write(STDOUT_FILENO, "Pour quitter, tapez 'exit'.\n",sizeof("Pour quitter, tapez 'exit'."));
    write(STDOUT_FILENO,"enseash %",sizeof("enseash %"));

    return 0;
}

