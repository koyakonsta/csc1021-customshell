#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <dirent.h>
#include <signal.h>
#include <ctype.h>
#include "man.h"
#include "utility.h"

/* 
Name: Konstantin O'Donnell-Dragovic
Student Number: 23924302
In submitting this work I acknowledge the DCU Academic Integrity Policy.
*/ 

int cd(cmd_settings cmd, char* PWD){
    char* arg = cmd.args[1];
    if (arg && arg[0]){ //if cmd.args is not NULL pointer and is not empty string
        if (chdir(arg) != 0){ //change dir and chk for error
            printf("Error changing directory to \"%s\"\n", arg);
            return 1;
        }
    }   
    else
        printf("%s\n", PWD);   //print CWD/PWD
        
    
        return 0;
}

void clear(){
    printf("\e[1;1H\e[2J"); //escape sequence to clear screen and reset cursor to 0,0
    //[https://stackoverflow.com/a/7660837]
}

int dir(cmd_settings cmd){
    char* arg = cmd.args[1];
    struct dirent* entry;
    
    DIR* directory = (arg) ? opendir(arg) : opendir("."); //open arg dir if not NULL pointer, otherwise current directory
    if (directory == NULL){ //Check dir not null
        printf("Error listing directory \"%s\"\n", arg);
        return 1;
    }
    
    while ((entry = readdir(directory))) //read dir entry
        printf("%s\n", entry->d_name); //print entry's name
        
        return 0;
}

void echo(cmd_settings cmd){ 
    char** arg = cmd.args;
    while (*++arg) printf("%s ", (*arg) ? *arg : ""); //Print argument if not NULL pointer, otherwise print nothing
    printf("\n");
}

int help(){
    int desc[2];
    if (pipe(desc)){ // Create pipe and chk for error
        printf("Error creating pipe!\n");
        return 1;
    }

    pid_t pid = fork();
        
    switch (pid){
        case 0: // Child 
            close(desc[1]); //close write
            dup2(desc[0], STDIN_FILENO); //equate stdin with pipe read fd
            execlp("more", "more", (char*)NULL);// Replace child image w/ more filter
            break;
        case -1: // Fork error
            printf("Fork error\n");
            break;
        default: // Parent
            close(desc[0]); // Close read
            write(desc[1], man, man_len); // write manpage
            close(desc[1]); // Close write
            wait(NULL);
            // while (getchar() != '\n');
            // kill(pid, SIGKILL);

            break;
    }

    return 0;

}
void pse(){
    while(getchar()!='\n'); //continually consume char from stdin until Enter is encountered
}
void quit(){
    exit(EXIT_SUCCESS); // Exit w/ success code
}

void env(cmd_settings cmd, char** environ){ // Pass in environ strings
    for (; *environ; environ++) //advance pointer until null string
        printf("%s\n", *environ); //print entry
}

cmd_settings command(char* arg){ //form cmd_settings struct from arg string to pass to exec and other commands
	cmd_settings a = {0}; //init struct zeroed out

    if (arg && *arg){ //if argument string is not null and not empty
        if (a.runbg = strstr(arg, "&") ? 1 : 0) *strstr(arg, "&")='\0'; //set runbg true if '&' in str to run in background; if true set char.'s loc. to NULL
        a.infile = strstr(arg, "<") ? strstr(arg, "<") + strlen("<") : NULL; //set infile string to 1 ahead location of '<' if present, else NULL
        a.outfile = strstr(arg, ">") ? strstr(arg, ">") + strlen(">>") : NULL; //set outfile --|-- to 2 ahead of '>>' if present, else NULL 
        a.outmode = strstr(arg, ">>") ? 1 : 0; //set outmode (mode of output file stream) to append/"a" if '>>' present, otherwise "w"/write
        if (a.infile){ //if infile is not null (infile string found)
            *(a.infile - strlen("<")) = '\0'; //set char before to null, to remove '<' and terminate prior string
            while (isspace(*a.infile)) a.infile++; //advance ptr. till non-space
            a.infile = strtok(a.infile, "' \t\n\"\'"); //tokenise by whitespace etc., so infile is "one word"
        }
        if (a.outfile){ //if outfile is not null (outfile string found)
            *(a.outfile - strlen(">>")) = '\0'; //set char 2 before to null, to remove 1st '>' in '>>' from prior chars and terminate prior string
            while (isspace(*a.outfile)) a.outfile++; //advance ptr. till non-space
            a.outfile = strtok(a.outfile, "' \t\n\"\'"); //tokenise by whitespace --||--
        }
        if (arg){ 
            while (isspace(*arg)) arg++; //advance argument string to first non-space
            
            //loop below splits arg into words and puts in a.args; due to prior process char*arg ends before any io redirection chars 
            a.args[1]=strtok(arg, " \n"); //tokenize 1st and place in 1st position (0th is argv[0] res. for prog.name)
            for (int i=2; (i<MAXLEN-1)&&(a.args[i]=strtok(NULL, " \n")); i++); //continue until a.args size limit reached or nothing left to tokenize
        }
    }
    return a;
}

void exec(char* cmd, cmd_settings opts, char* CWD, char* PWD){ //execute a command
    fflush(stdin); fflush(stdout); //flush io
    int oldin = dup(STDOUT_FILENO), oldout = dup(STDIN_FILENO); //filedescs to restore stdin/stdout
    // int desc[2];
    // if (pipe(desc)){ // Create pipe and chk for error
    //     printf("Error creating pipe!\n");
    //     return 1;
    // }

    // printf("|%s|%s|%s|%s|\n\n",  //fork-exec debugging
    //     opts.args[0] ? opts.args[0] : "null", 
    //     opts.infile ? opts.infile : "null", 
    //     opts.outfile ? opts.outfile : "null",
    //     opts.runbg ? "&" : ""
    // );

    int child_in = (opts.infile) ? ((child_in=open(opts.infile, O_RDWR))) : STDIN_FILENO; //open input file if nonempty/nonnull else equate stdin
    int child_out = (opts.outfile) ? (child_out=open(opts.outfile, O_WRONLY | O_CREAT | ((opts.outmode) ? O_APPEND : O_TRUNC), 0777)) : STDOUT_FILENO; //--|-- for output file
    
    if ((child_in==-1) || (child_out==-1)){
        printf("File open error: %s file\n", (child_in==-1) ? "input" : "output"); return;
    }

    else    
    if (cmd){
        if (child_in!=STDIN_FILENO){ 
            if (dup2(child_in, STDIN_FILENO) == -1) printf("dup2 fail!\n");
            close(child_in); 
        }
        if (child_out!=STDOUT_FILENO){ 
            if (dup2(child_out, STDOUT_FILENO) == -1) printf("dup2 fail!\n");
            close(child_out); 
        }

        if      (strcmp(cmd, "cd")     ==0) cd(opts, PWD); //if builtin function, call corresp. func. w/ opts, etc.
        else if (strcmp(cmd, "clear")  ==0) clear();
        else if (strcmp(cmd, "dir")    ==0) dir(opts); 
        else if (strcmp(cmd, "quit")   ==0) quit();
        else if (strcmp(cmd, "pause")  ==0) pse();
        else if (strcmp(cmd, "echo")   ==0) echo(opts); 
        else if (strcmp(cmd, "help")   ==0) help();
        else if (strcmp(cmd, "environ")==0) env(opts, environ);
        else {  //otherwise fork-exec external command
            pid_t pid = fork();
            switch (pid){
                case 0: // Child process
                    setenv("PARENT", CWD, 1); //set PARENT envvar
                    opts.args[0]=cmd; //set 0th arg, argv[0] to program name
                    if (execvp(cmd, opts.args) == -1){ //exec, check if exec fail
                        printf("External command \"%s\" failed: check spelling and permissions\n", cmd);
                        exit(EXIT_FAILURE);
                    }
                    break;
                case -1: // Fork error
                    printf("Fork error\n");
                    break;
                default: // Parent process
                    if (!(opts.runbg)) waitpid(pid); //wait for child if runbg is not enabled
                    break;
                }
            }
        
        // printf("got here! \n");
        fflush(stdin); dup2(oldin, STDIN_FILENO); close(oldin); //restore io & close fildescs
        fflush(stdout); dup2(oldout, STDOUT_FILENO); close(oldout);
    }

    return;
}