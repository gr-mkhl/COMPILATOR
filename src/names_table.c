#include "names_table.h"

table_t names_table = {};

void InitNamesTable()
{
    if (names_table.var_names_arr != NULL)
        return;

    names_table.var_names_arr = (table_cell_t*) calloc(TABLE_INIT_CAPACITY, sizeof(table_cell_t));
    names_table.table_capacity = TABLE_INIT_CAPACITY;
    names_table.table_size = 0;
}

size_t TryFindVarName( const char* var_name )
{
    assert(var_name);

    if (names_table.table_capacity == 0)
        InitNamesTable();

    for (size_t i = 0; i < names_table.table_size; i++)
    {
        if (strcmp(var_name, names_table.var_names_arr[i].var_name) == 0)
            return names_table.var_names_arr[i].ram_ip;
    }

    return AddNewVarName(var_name);
}

size_t AddNewVarName( const char* var_name )
{
    assert(var_name);

    if (names_table.table_size == names_table.table_capacity)
    {
        names_table.var_names_arr = (table_cell_t*) realloc(names_table.var_names_arr, 2 * names_table.table_capacity * sizeof(table_cell_t));
        names_table.table_capacity *= 2;
    }

    strcpy(names_table.var_names_arr[names_table.table_size].var_name, var_name);
    names_table.var_names_arr[names_table.table_size].ram_ip = names_table.table_size;
    names_table.table_size++;

    return names_table.var_names_arr[names_table.table_size - 1].ram_ip;
}

void DumpVarNameTable()
{
    for (size_t i = 0; i < names_table.table_size; i++)
    {
        printf("[%zu] -> name:<%s> ram_ip:%zu\n", i, names_table.var_names_arr[i].var_name, names_table.var_names_arr[i].ram_ip);
    }
}

