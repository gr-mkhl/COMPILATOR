#ifndef _SYNTAX_TREE_H_
#define _SYNTAX_TREE_H_

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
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
    ADD   = 0,            // '+'
    SUB   = 1,            // '-'
    MUL   = 2,            // '*'
    DIV   = 3,            // '/'
    ASSIGN  = 4,          // "new length is"
    LB  = 5,              // '('
    RB  = 6,              // ')'
    IF  = 7,              // "if"
    WHILE  = 8,           // "play as"
    BEGIN  = 9,           // "snake head"
    END  = 10,            // "snake tail"
    SEMICOLON  = 11,      // '\'
    END_OF_PROG = 12,     // "finish game"
    OPERATOR  = 13,       //  <not terminal>
    OP_MORE   = 14,       // "longer than"
    OP_LESS   = 15,       // "shorter than"
    OP_EQUAL  = 16,       // "as long as"
    OP_SQRT   = 17,       // "sqrt"
    OP_OUT    = 18,       // "shhh"
    OP_NEQUAL = 19,       // "not as long as"
    OP_ABORT  = 20,       // "GAME OVER"
    OP_START  = 21        // "start new game"
};

#define NUMBER_OF_OPERATORS 22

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

struct tokenizer_context_t
{
    syntax_node_t* tokens_arr;
    size_t current_token_id;
    const char* code_text;
    size_t pos;
    const size_t buffer_size;
};

struct tokens_t
{
    syntax_node_t* tokens_arr;
    size_t num_of_tokens;
    syntax_node_t* root;
};

int DumpSyntaxNode( syntax_node_t* node, size_t rank, FILE* file );
void GraphDumpSyntaxTree( syntax_node_t* root );

syntax_node_t* NewSyntaxNode( type_t new_node_type, arg_value new_value,
                              syntax_node_t* new_left, syntax_node_t* new_right );

void DestroySyntaxTokenTree( tokens_t* tokens );
void DeleteSyntaxNode( syntax_node_t* node, uintptr_t first, uintptr_t last );



#endif
