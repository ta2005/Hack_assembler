#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>
#include "Parser.h"
#include "Symbols_table.h"

//implement adding L_labels
//add and adder

label * table[TABLE_LENGTH];

void remove_white_space(char *str) {
    char *start = str;
    char *end;

    while (isspace((unsigned char)*start)) start++;

    if (*start == 0) {
        *str = 0;
        return;
    }

    end = start + strlen(start) - 1;

    while (end > start && isspace((unsigned char)*end)) end--;

    *(end + 1) = '\0';

    memmove(str, start, end - start + 2);
}

//this is the jenkis_one_at_a_time_hash
uint32_t hash(const uint8_t* key) {
    size_t length=strnlen(key,MAX_LENGTH);
    size_t i = 0;
    uint32_t hash = 0;
    while (i != length) {
	hash += key[i++];
	hash += hash << 10;
	hash ^= hash >> 6;
    }
    hash += hash << 3;
    hash ^= hash >> 11;
    hash += hash << 15;
    return hash%TABLE_LENGTH;
}


void table_init(){
    for (int i=0;i<TABLE_LENGTH;i++){
	table[i]=NULL;
    }   
}

bool table_insert_label(label* l){
    if (l==NULL) return false;
    uint32_t index=hash(l->name);
    l->next=table[index];
    table[index]=l;
    return true;
}

label * table_find(char *label_name){
    uint32_t index=hash(label_name);
    label * curr=table[index];
    while(curr!=NULL && strncmp(label_name,curr->name,MAX_LENGTH)){
	curr=curr->next;
    }
    return curr;
}

bool label_add(char* name,uint32_t address){
    if (table_find(name)!= NULL) return false;
    label * l=malloc(sizeof(label));
    if (!l) return false;
    l->address=address;
    strncpy(l->name,name,MAX_LENGTH-1);
    return table_insert_label(l);
}

void table_print(){
    for (int i=0;i<TABLE_LENGTH;i++){
	if (table[i]==NULL){

	}else{
	    label *curr=table[i];
	    while (curr!=NULL){
		printf("\t%d %s %d\n",i,curr->name,curr->address);
		curr=curr->next;
	    }
	}
    }
}
void delete_table(){
    for (int i=0;i<TABLE_LENGTH;i++){
	 if (table[i]!=NULL){
		free(table[i]);
	}
    }
}
	
//add check for a failed add
uint32_t create_table(FILE *fp){
    table_init();
    //predefined symbols
    label_add("SP",0);
    label_add("LCL",1);
    label_add("ARG",2);
    label_add("THIS",3);
    label_add("THAT",4);
    label_add("R0",0);
    label_add("R1",1);
    label_add("R2",2);
    label_add("R3",3);
    label_add("R4",4);
    label_add("R5",5);
    label_add("R6",6);
    label_add("R7",7);
    label_add("R8",8);
    label_add("R9",9);
    label_add("R10",10);
    label_add("R11",11);
    label_add("R12",12);
    label_add("R13",13);
    label_add("R14",14);
    label_add("R15",15);
    label_add("SCREEN",16384);
    label_add("KBD",24576);
    //adding labels
    uint32_t add=0;
    char *line=(char *)malloc(sizeof(char)*MAX_LENGTH);
    size_t size=MAX_LENGTH;
    while(getline(&line,&size,fp)!=-1){
	remove_white_space(line);
	switch (command_type(line)){
	    case COMM: break;
	    case L: label_add(symbol(line),add);break;
	    default: add++;
	}
    }
    rewind(fp);
    //adding user_defined variables
    add=16;
    while(getline(&line,&size,fp)!=-1){
	remove_white_space(line);
	switch (command_type(line)){
	    case COMM: break;
	    case A: add+=(label_add(symbol(line),add)==true);break;
	}
    }
    rewind(fp);
    free(line);
    return 0;
}


