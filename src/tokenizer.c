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
        else if (IsAlphaOrUnderscore(context.code_text[context.pos]))
        {
            if (CheckOpLetterKeyWords(&context))
                continue;
            if (CheckVarName(&context))
                continue;
        }
        else if (isdigit(context.code_text[context.pos]))
        {
            int number = 0;

            while (isdigit(context.code_text[context.pos]) &&
                   context.pos < context.buffer_size)
            {
                number = 10 * number + (context.code_text[context.pos++] - '0');
            }
            context.tokens_arr[context.current_token_id].node_type = CNST;
            context.tokens_arr[context.current_token_id].arg.cnst = number;
GraphDumpSyntaxTree(&context.tokens_arr[context.current_token_id]);
            context.current_token_id++;
            continue;
        }
        else if (context.code_text[context.pos] == '+')
        {
            context.tokens_arr[context.current_token_id].node_type = OP;
            context.tokens_arr[context.current_token_id].arg.op = ADD;
GraphDumpSyntaxTree(&context.tokens_arr[context.current_token_id]);
            context.current_token_id++;
            context.pos++;
            continue;
        }
        else if (context.code_text[context.pos] == '-')
        {
            context.tokens_arr[context.current_token_id].node_type = OP;
            context.tokens_arr[context.current_token_id].arg.op = SUB;
GraphDumpSyntaxTree(&context.tokens_arr[context.current_token_id]);
            context.current_token_id++;
            context.pos++;
            continue;
        }

        else if (context.code_text[context.pos] == '*')
        {
            context.tokens_arr[context.current_token_id].node_type = OP;
            context.tokens_arr[context.current_token_id].arg.op = MUL;
GraphDumpSyntaxTree(&context.tokens_arr[context.current_token_id]);
            context.current_token_id++;
            context.pos++;
            continue;
        }

        else if (context.code_text[context.pos] == '/')
        {
            context.tokens_arr[context.current_token_id].node_type = OP;
            context.tokens_arr[context.current_token_id].arg.op = DIV;
GraphDumpSyntaxTree(&context.tokens_arr[context.current_token_id]);
            context.current_token_id++;
            context.pos++;
            continue;
        }

        else if (context.code_text[context.pos] == '=')
        {
            context.tokens_arr[context.current_token_id].node_type = OP;
            context.tokens_arr[context.current_token_id].arg.op = ASSIGN;
GraphDumpSyntaxTree(&context.tokens_arr[context.current_token_id]);
            context.current_token_id++;
            context.pos++;
            continue;
        }

        else if (context.code_text[context.pos] == '(')
        {
            context.tokens_arr[context.current_token_id].node_type = OP;
            context.tokens_arr[context.current_token_id].arg.op = LB;
GraphDumpSyntaxTree(&context.tokens_arr[context.current_token_id]);
            context.current_token_id++;
            context.pos++;
            continue;
        }

        else if (context.code_text[context.pos] == ')')
        {
            context.tokens_arr[context.current_token_id].node_type = OP;
            context.tokens_arr[context.current_token_id].arg.op = RB;
GraphDumpSyntaxTree(&context.tokens_arr[context.current_token_id]);
            context.current_token_id++;
            context.pos++;
            continue;
        }

        else if (context.code_text[context.pos] == ';')
        {
            context.tokens_arr[context.current_token_id].node_type = OP;
            context.tokens_arr[context.current_token_id].arg.op = SEMICOLON;
GraphDumpSyntaxTree(&context.tokens_arr[context.current_token_id]);
            context.current_token_id++;
            context.pos++;
            continue;
        }

        else if (context.code_text[context.pos] == '$')
        {
            context.tokens_arr[context.current_token_id].node_type = OP;
            context.tokens_arr[context.current_token_id].arg.op = END_OF_PROGRAMM;
GraphDumpSyntaxTree(&context.tokens_arr[context.current_token_id]);
            context.current_token_id++;
            context.pos++;
        }
        else
        {
            fprintf(stderr, "LEXICAL_ERROR\n");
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
    if (context->pos + strlen("if") < context->buffer_size)
    {
        if (strncmp(&(context->code_text[context->pos]), "if", strlen("if")) == 0)
        {
            context->tokens_arr[context->current_token_id].node_type = OP;
            context->tokens_arr[context->current_token_id].arg.op = IF;
GraphDumpSyntaxTree(&context->tokens_arr[context->current_token_id]);
            context->current_token_id++;
            context->pos += strlen("if");
            return 1;
        }
    }
    if (context->pos + strlen("while") < context->buffer_size)
    {
        if (strncmp(&(context->code_text[context->pos]), "while", strlen("while")) == 0)
        {
            context->tokens_arr[context->current_token_id].node_type = OP;
            context->tokens_arr[context->current_token_id].arg.op = WHILE;
GraphDumpSyntaxTree(&context->tokens_arr[context->current_token_id]);
            context->current_token_id++;
            context->pos += strlen("while");
            return 1;
        }
    }
    if (context->pos + strlen("begin") < context->buffer_size)
    {
        if (strncmp(&(context->code_text[context->pos]), "begin", strlen("begin")) == 0)
        {
            context->tokens_arr[context->current_token_id].node_type = OP;
            context->tokens_arr[context->current_token_id].arg.op = BEGIN;
GraphDumpSyntaxTree(&context->tokens_arr[context->current_token_id]);
            context->current_token_id++;
            context->pos += strlen("begin");
            return 1;
        }
    }
    if (context->pos + strlen("begin") < context->buffer_size)
    {
        if (strncmp(&(context->code_text[context->pos]), "end", strlen("end")) == 0)
        {
                context->tokens_arr[context->current_token_id].node_type = OP;
                context->tokens_arr[context->current_token_id].arg.op = END;
GraphDumpSyntaxTree(&context->tokens_arr[context->current_token_id]);
                context->current_token_id++;
                context->pos += strlen("end");
                return 1;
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
GraphDumpSyntaxTree(&context->tokens_arr[context->current_token_id]);
    context->current_token_id++;

    return 1;
}
