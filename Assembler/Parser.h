#ifndef _PARSER_H
#define _PARSER_H


enum command{
    A,L,COMM,C
};

typedef enum command command;

command command_type(char* );
char* symbol(char*);
void dest(char*,char* );
void comp(char*,char* );
void jump(char*,char* );

#endif
