#ifndef _BACKEND_H_
#define _BACKEND_H_

#include <assert.h>
#include <stdio.h>
#include <assert.h>

#include "syntax_tree.h"

#define ASM(...) fprintf(asm_file, __VA_ARGS__)

void TranslateASTtoAsm( const char* filename, syntax_node_t* root );
void TranslateNodeToAsm( syntax_node_t* node, size_t* next_label );

#endif
