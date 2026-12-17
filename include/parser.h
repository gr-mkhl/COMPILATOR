#ifndef _PARSER_H_
#define _PARSER_H_

#include <assert.h>
#include <stdlib.h>
#include <stdnoreturn.h>
#include "syntax_tree.h"

//===============================dsl=============================//
#define _OP(LEFT, RIGHT) NewSyntaxNode(OP, {.op = OPERATOR}, LEFT, RIGHT)

[[noreturn]] void SyntaxError( size_t* pos );
syntax_node_t* SyntaxAnalyzer( tokens_t* code_tokens );
syntax_node_t* GetGrammar( syntax_node_t* tokens_arr, size_t* pos );
syntax_node_t* GetOperator( syntax_node_t* tokens_arr, size_t* pos );
syntax_node_t* GetIfOrWhile( syntax_node_t* tokens_arr, size_t* pos );
syntax_node_t* TryGetAssignment( syntax_node_t* tokens_arr, size_t* pos );
syntax_node_t* GetComparison( syntax_node_t* tokens_arr, size_t* pos );
syntax_node_t* GetExpression( syntax_node_t* tokens_arr, size_t* pos );
syntax_node_t* GetTerm( syntax_node_t* tokens_arr, size_t* pos );
syntax_node_t* GetFactor( syntax_node_t* tokens_arr, size_t* pos );
syntax_node_t* TryGetVariable( syntax_node_t* tokens_arr, size_t* pos );
syntax_node_t* TryGetNumber( syntax_node_t* tokens_arr, size_t* pos );

#endif
