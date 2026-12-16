#ifndef _TOKENIZER_H_
#define _TOKENIZER_H_

#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include "syntax_tree.h"
#include "names_table.h"
#include "tools.h"


tokens_t TokenizeCodeText( const char* code_text, const size_t text_len );
int CheckOpLetterKeyWords( tokenizer_context_t* context );
int CheckVarName( tokenizer_context_t* context );

#endif
