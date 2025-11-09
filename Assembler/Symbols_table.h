#ifndef _SYMNBOL_TABLE_H
#define _SYMNBOL_TABLE_H

#define MAX_LENGTH 50
#define TABLE_LENGTH 1000

struct label{
    char name[MAX_LENGTH];
    uint32_t address;
    struct label * next;
};
typedef struct label label;

extern label * table[TABLE_LENGTH];

void table_print();
uint32_t create_table(FILE *);
label * table_find(char *);
void delete_table();
void remove_white_space(char *);

#endif
