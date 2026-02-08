/* 
Name: Konstantin O'Donnell-Dragovic
Student Number: 23924302
In submitting this work I acknowledge the DCU Academic Integrity Policy.
*/ 

#define MAXLEN 1000

extern char **environ;

typedef struct {
    char* args[1000];
    char* infile;
    char* outfile;
    int outmode;
    int runbg;
} cmd_settings;


int cd(cmd_settings cmd, char* PWD);
void clear();
int dir(cmd_settings cmd);
void echo(cmd_settings cmd);
int help();
void pse();
void quit();
void env(cmd_settings cmd, char** environ);
cmd_settings command(char* arg);
void exec(char* cmd, cmd_settings opts, char* CWD, char* PWD);
