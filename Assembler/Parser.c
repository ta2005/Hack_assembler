#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Parser.h"

command command_type(char * s) {
    switch (s[0]){
	case '@' : return A;break; //A_command
	case '(' : return L;break; //Label
	case '\0':
	case '/' : return COMM;break; //comment
	default  : return C;break; //c command
    }
    return 1;
}

char* symbol(char* s) {
    switch (s[0]){
	case '@' : return s+1;
	case '(' : s[strlen(s)-1]='\0'; return s+1;
	default  : return s;
    }
    return s;
}

//these don't even free memeory
void dest(char* s,char* destVal) {
    if (strchr(s,'='))
        sscanf(s,"%[^=]",destVal);
    else
        strcpy(destVal,"NULL");
}

void comp(char* s,char* compVal) {
    if (strchr(s,'='))
        if (strchr(s,';'))
            sscanf(strchr(s,'=')+1,"%[^;]",compVal);
        else
            sscanf(strchr(s,'=')+1,"%s",compVal);
    else
        if (strchr(s,';'))
            sscanf(s,"%[^;]",compVal);
        else
            sscanf(s,"%s",compVal);
}

void jump(char* s,char* jmpVal) {
    if (strchr(s,';'))
        strcpy(jmpVal,strchr(s,';')+1);
    else
        strcpy(jmpVal,"NULL");
}
