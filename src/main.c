#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <dirent.h>
#include <signal.h>
#include "utility.h"

/* 
Name: Konstantin O'Donnell-Dragovic
Student Number: 23924302
In submitting this work I acknowledge the DCU Academic Integrity Policy.
*/ 

char PWD[MAXLEN] = {0}; //pwd string
char CWD[MAXLEN] = {0}; //cwd string, for setenv
char line[MAXLEN] = {0}; //line string for reading input
const char* prompt = "┌ ░▒▓ %s ▓▒░\n└ "; //commandline prompt string


int main(int argc, char* argv[]){
    // char* line = calloc(MAXLEN, sizeof(char));
    FILE* stream;
    char* cmd;
    
    setenv("SHELL", strcat(getcwd(CWD, MAXLEN), "/customshell"), 1); //set SHELL envar to [PATH]/customshell

    if (argc>1){ //if argx>1 then script was supplied
        stream = fopen(argv[1], "r"); //set stream to 
        if (stream == NULL){ //chk fopen error
            printf("Error opening script %s (file may not exist)\n", argv[1]);
            exit(EXIT_FAILURE);
        }
    }else{
        stream = stdin; //otherwise stream is stdin
    }
    
    (void)getcwd(PWD, MAXLEN); printf((argc>1) ? "" : prompt, PWD); //print PWD
    while (fgets(line, MAXLEN, stream)){ //read command line from stream
        cmd = strtok(line, "' \t\n\"\'"); //tokenize by whitespace, newline, quotes, the command name
        
        exec(cmd, command(strtok(NULL, "\n")), CWD, PWD);
        
        (void)getcwd(PWD, MAXLEN); printf((argc>1) ? "" : prompt, PWD); //print prompt w/ CWD/PWD if not in batch mode
    }
    
    return 0;
}

