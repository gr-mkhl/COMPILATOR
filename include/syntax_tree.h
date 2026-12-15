#ifndef _SYNTAX_TREE_H_
#define _SYNTAX_TREE_H_

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>
#include <math.h>
#include <tools.h>
#include <log.h>


enum type_t
{
    OP   = 0,
    VAR  = 1,
    CNST = 2
};

enum type_of_op
{
    ADD  = 0,            // '+'
    SUB  = 1,            // '-'
    MUL  = 2,            // '*'
    DIV  = 3,            // '\'
    ASSIGN = 4,          // '='
    LB = 5,              // '('
    RB = 6,              // ')'
    IF = 7,              // "if"
    WHILE = 8,           // "while"
    BEGIN = 9,           // "begin"
    END = 10,            // "end"
    SEMICOLON = 11,      // ';'
    END_OF_PROGRAMM = 12 // '$'
};

extern const char* op_name_string[];

struct var_t
{
    size_t var_index;
    char var_name[21];
};

union arg_value
{
    type_of_op  op;
    var_t   var;
    double  cnst;
};

struct syntax_node_t
{
    type_t node_type;
    arg_value arg;
    syntax_node_t* left;
    syntax_node_t* right;
};

int DumpSyntaxNode( syntax_node_t* node, size_t rank, FILE* file );
void GraphDumpSyntaxTree( syntax_node_t* root );


#endif
