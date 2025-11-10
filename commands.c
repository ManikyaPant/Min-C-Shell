#include <stdlib.h>
#include <stdio.h>
#include <string.h>

char *ltrim(char *s){
    while(isspace(*s)) s++;
    return s;
}

char *rtrim(char *s){

    char* back = s + strlen(s);
    while(isspace(*--back));
    *(back+1) = '\0';
    return s;
}

char *trim_begin_end(char *s){

    return rtrim(ltrim(s)); 
}


void process_command(char* s){
    s = trim_begin_end(s);
    const char d[4] =  " ";

    char *tok;

    tok = strtok(s,d);

    if(tok!=0) {
        if(strcmp(tok,"echo") ==0){
            // get all the token and add it to the buff
            tok = strcat(tok)
        }
    }
}