#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "code.h"
#include "Parser.h"
#include "Symbols_table.h"

void base10to2(int a,char *res) {
    res[15]='\0';
    for (int i=14;i>=0;i--){
	res[i]='0'+a%2;
	a=a>>1;
    }
}

//use a hash table for the code.c file
//parser there a useless function 
//also a hash table would be useful in the table of symbols 
//handling multiple files
//add memoroy safety reallocatoin and stuff
//
int main(int argc ,char * argv[]) {

    if (argc<2) { 
	printf("Please give one argument");
	exit(1);
    }

    FILE * fp=fopen(argv[1],"r");
    size_t size=100;
    char * res	   =(char *)malloc(sizeof(char)*16);
    char * desVal  =(char *)malloc(sizeof(char)*16);
    char * compVal =(char *)malloc(sizeof(char)*16);
    char * jmpVal  =(char *)malloc(sizeof(char)*16);
    char * line    =(char *)malloc(sizeof(char)*MAX_LENGTH);

    int cmd;
    if (!fp){
	perror("fopen failed");
	exit(2);
    }

    char * fname=(char*)malloc(sizeof(char)*(strlen(argv[1])+1));
    sscanf(argv[1],"%[^.]",fname);
    strcat(fname,".hack");
    FILE* rp=fopen(fname,"w");

    if (!rp){
	perror("fopen failed");
	exit(2);
    }

    create_table(fp);
    while (getline(&line,&size,fp)!=-1) {
	if(feof(fp)) continue;
	remove_white_space(line);
	switch (command_type(line)){
	    case C : 
		comp(line,compVal);
		dest(line,desVal);
		jump(line,jmpVal);
		fprintf(rp,"111%s%s%s\n",code_cmp(compVal),code_dest(desVal),code_jump(jmpVal)); 
		break;
	    case A:
		if (isdigit((unsigned char)line[1])){
		    base10to2(atoi(line+1),res);
		}else{
		    base10to2(table_find(symbol(line))->address,res);
		}
		fprintf(rp,"0%15s\n",res);
		break;
	    default : continue;
	}
    }
    switch (command_type(line)){
	case C : 
	    comp(line,compVal);
	    dest(line,desVal);
	    jump(line,jmpVal);
	    fprintf(rp,"111%s%s%s",code_cmp(compVal),code_dest(desVal),code_jump(jmpVal)); 
	    break;
	case A:
	    if (isdigit((unsigned char)line[1])){
		base10to2(atoi(line+1),res);
	    }else{
		base10to2(table_find(symbol(line))->address,res);
	    }
	    fprintf(rp,"0%15s",res);
	    break;
    }
    free(line);
    free(res);
    free(desVal);
    free(compVal);
    free(jmpVal);
    fclose(fp);
    fclose(rp);
    delete_table();
    return  0;
}
