#include "tokenizer.h"


tokens_t TokenizeCodeText( const char* code_text, const size_t text_len )
{
    assert(code_text);

    syntax_node_t* tokens_arr = (syntax_node_t*) calloc(text_len, sizeof(syntax_node_t));
    assert(tokens_arr);

    tokenizer_context_t context = {
                                    .tokens_arr = tokens_arr,
                                    .current_token_id = 0,
                                    .code_text = code_text,
                                    .pos = 0,
                                    .buffer_size = text_len
                                  };


    while (context.pos < context.buffer_size)
    {
        if (isspace(context.code_text[context.pos]))
            context.pos++;
        else if (CheckOpLetterKeyWords(&context))
            continue;
        else if (IsAlphaOrUnderscore(context.code_text[context.pos]))
        {
            if (CheckVarName(&context))
                continue;
        }
        else if (isdigit(context.code_text[context.pos]))
        {

            const char* begin_of_number = &context.code_text[context.pos];
            char* end_of_number   = NULL;

            double number = strtod(begin_of_number, &end_of_number);

            context.tokens_arr[context.current_token_id].node_type = CNST;
            context.tokens_arr[context.current_token_id].arg.cnst = number;

            context.pos += (size_t)(end_of_number - begin_of_number);
            context.current_token_id++;
            continue;
        }
        else
        {
            fprintf(stderr, "LEXICAL_ERROR: %s\n", &context.code_text[context.pos]);
            assert(0);
        }
    }

    syntax_node_t* temp_arr = (syntax_node_t*) realloc(context.tokens_arr, context.current_token_id * sizeof(syntax_node_t));
    assert(temp_arr);

    context.tokens_arr = temp_arr;

    return {context.tokens_arr, context.current_token_id};
}

int CheckOpLetterKeyWords( tokenizer_context_t* context )
{
    for (size_t op_id = 0; op_id < NUMBER_OF_OPERATORS; op_id++)
    {
        size_t op_id_name_len = strlen(op_name_string[op_id]);

        if (context->pos + op_id_name_len < context->buffer_size)
        {
            if (strncmp(&(context->code_text[context->pos]), op_name_string[op_id], op_id_name_len) == 0)
            {
                context->tokens_arr[context->current_token_id].node_type = OP;
                context->tokens_arr[context->current_token_id].arg.op = (type_of_op)op_id;
                context->current_token_id++;
                context->pos += op_id_name_len;
                return 1;
            }
        }
    }

    return 0;
}

int CheckVarName( tokenizer_context_t* context )
{
    char name_buffer[21] = {};
    name_buffer[0] = context->code_text[context->pos++];

    size_t i = 1;

    while ((IsAlphaOrUnderscore(context->code_text[context->pos]) || isdigit(context->code_text[context->pos]))
           && i < 21 && context->pos < context->buffer_size)
    {
        name_buffer[i++] = context->code_text[context->pos++];
    }

    context->tokens_arr[context->current_token_id].node_type = VAR;
    strcpy(context->tokens_arr[context->current_token_id].arg.var.var_name, name_buffer);
    context->tokens_arr[context->current_token_id].arg.var.var_index = TryFindVarName(name_buffer);
    context->current_token_id++;

    return 1;
}
