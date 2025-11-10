#include <unistd.h>
#include <stdio.h>


int main() {
    char hostname[256];
    char cwd[256];

    getcwd(cwd,8);
    printf("%s\n",cwd);
    
}