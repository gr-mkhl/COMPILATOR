#ifndef _NAMES_TABLE_H_
#define _NAMES_TABLE_H_

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <assert.h>

#define TABLE_INIT_CAPACITY 10

struct table_cell_t
{
    char var_name[21];
    size_t ram_ip;
};

struct table_t
{
    table_cell_t* var_names_arr;
    size_t table_capacity;
    size_t table_size;
};

extern table_t names_table;

void InitNamesTable();
void DumpVarNameTable();
size_t AddNewVarName( const char* var_name );
size_t TryFindVarName( const char* var_name );

#endif
