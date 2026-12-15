#ifndef _TOKENIZER_H_
#define _TOKENIZER_H_

#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include "syntax_tree.h"
#include "tools.h"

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
};

tokens_t TokenizeCodeText( const char* code_text, const size_t text_len );
int CheckOpLetterKeyWords( tokenizer_context_t* context );
int CheckVarName( tokenizer_context_t* context );

#endif
