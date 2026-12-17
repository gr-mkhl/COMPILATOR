#include "parser.h"


syntax_node_t* SyntaxAnalyzer( tokens_t* code_tokens )
{
    assert(code_tokens);
    assert(code_tokens->tokens_arr);

    size_t pos = 0;

    code_tokens->root = GetGrammar(code_tokens->tokens_arr, &pos);

    return code_tokens->root;
}

syntax_node_t* GetGrammar( syntax_node_t* tokens_arr, size_t* pos )
{
    assert(tokens_arr);

    if (tokens_arr[*pos].node_type == OP &&
        tokens_arr[*pos].arg.op == OP_START)
    {
        (*pos)++;
    }
    else
        SyntaxError(pos);

    size_t* grammar_pos = pos;
    syntax_node_t* val = _OP(GetOperator(tokens_arr, pos), NULL);
    if (val->left == NULL)
        SyntaxError(grammar_pos);

    syntax_node_t* prev = val;
    syntax_node_t* temp = NULL;

    while ((temp = GetOperator(tokens_arr, pos)) != NULL)
    {
        prev->right = _OP(temp, NULL);
        prev = prev->right;
    }

    if (tokens_arr[*pos].node_type == OP &&
        tokens_arr[*pos].arg.op == END_OF_PROG)
    {
        prev->right = &tokens_arr[*pos];
        (*pos)++;
    }
    else
       SyntaxError(pos);

    return val;
}

syntax_node_t* GetOperator( syntax_node_t* tokens_arr, size_t* pos )
{
    assert(tokens_arr);

    syntax_node_t* val = NULL;

    if (tokens_arr[*pos].node_type == OP &&
        tokens_arr[*pos].arg.op == IF)
    {
        (*pos)++;
        val = GetIfOrWhile(tokens_arr, pos);
    }
    else if (tokens_arr[*pos].node_type == OP &&
        tokens_arr[*pos].arg.op == WHILE)
    {
        (*pos)++;
        val = GetIfOrWhile(tokens_arr, pos);
    }
    else if (tokens_arr[*pos].node_type == OP &&
        tokens_arr[*pos].arg.op == OP_ABORT)
    {
        val = &tokens_arr[*pos];
        (*pos)++;
        if (tokens_arr[*pos].node_type == OP &&
            tokens_arr[*pos].arg.op == SEMICOLON)
        {
            (*pos)++;
        }
        else
            SyntaxError(pos);
    }
    else if (tokens_arr[*pos].node_type == OP &&
             tokens_arr[*pos].arg.op == OP_OUT)
    {
        val = &tokens_arr[*pos];
        (*pos)++;
        val->right = GetComparison(tokens_arr, pos);

        if (tokens_arr[*pos].node_type == OP &&
            tokens_arr[*pos].arg.op == SEMICOLON)
        {
            (*pos)++;
        }
        else
        SyntaxError(pos);
    }
    else
        val = TryGetAssignment(tokens_arr, pos);

    return val;
}

syntax_node_t* GetIfOrWhile( syntax_node_t* tokens_arr, size_t* pos )
{
    assert(tokens_arr);

    syntax_node_t* val = &tokens_arr[*pos - 1];

    val->left = GetComparison(tokens_arr, pos);

    if (tokens_arr[*pos].node_type == OP &&
        tokens_arr[*pos].arg.op == BEGIN)
    {
        (*pos)++;

        syntax_node_t* prev = val;
        syntax_node_t* temp = NULL;

        while ((temp = GetOperator(tokens_arr, pos)) != NULL)
        {
            prev->right = _OP(temp, NULL);
            prev = prev->right;
        }

        assert(tokens_arr[*pos].node_type == OP && tokens_arr[*pos].arg.op == END);
        (*pos)++;
    }
    else
        SyntaxError(pos);

    return val;
}

syntax_node_t* TryGetAssignment( syntax_node_t* tokens_arr, size_t* pos )
{
    assert(tokens_arr);

    syntax_node_t* val = NULL;
    syntax_node_t* var = TryGetVariable(tokens_arr, pos);

    if (var == NULL)
        return NULL;

    if (tokens_arr[*pos].node_type == OP &&
        tokens_arr[*pos].arg.op == ASSIGN)
    {
        val = &tokens_arr[*pos];
        val->left = var;
        (*pos)++;
    }
    else
        SyntaxError(pos);

    val->right = GetComparison(tokens_arr, pos);

    if (tokens_arr[*pos].node_type == OP &&
        tokens_arr[*pos].arg.op == SEMICOLON)
    {
        (*pos)++;
    }
    else
       SyntaxError(pos);

    return val;
}

syntax_node_t* GetComparison( syntax_node_t* tokens_arr, size_t* pos )
{
    assert(tokens_arr);

    syntax_node_t* val = GetExpression(tokens_arr, pos);

    while ((tokens_arr[*pos].node_type == OP && tokens_arr[*pos].arg.op == OP_MORE)  ||
           (tokens_arr[*pos].node_type == OP && tokens_arr[*pos].arg.op == OP_LESS)  ||
           (tokens_arr[*pos].node_type == OP && tokens_arr[*pos].arg.op == OP_EQUAL) ||
           (tokens_arr[*pos].node_type == OP && tokens_arr[*pos].arg.op == OP_NEQUAL))
    {
        syntax_node_t* op = &tokens_arr[*pos];
        (*pos)++;

        syntax_node_t* val2 = GetExpression(tokens_arr, pos);

        op->left = val;
        op->right = val2;
        val = op;
    }

    return val;
}

syntax_node_t* GetExpression( syntax_node_t* tokens_arr, size_t* pos )
{
    assert(tokens_arr);

    syntax_node_t* val = GetTerm(tokens_arr, pos);

    while ((tokens_arr[*pos].node_type == OP && tokens_arr[*pos].arg.op == ADD) ||
           (tokens_arr[*pos].node_type == OP && tokens_arr[*pos].arg.op == SUB))
    {
        syntax_node_t* op = &tokens_arr[*pos];
        (*pos)++;

        syntax_node_t* val2 = GetTerm(tokens_arr, pos);

        op->left = val;
        op->right = val2;
        val = op;
    }

    return val;
}

syntax_node_t* GetTerm( syntax_node_t* tokens_arr, size_t* pos )
{
    assert(tokens_arr);

    syntax_node_t* val = GetFactor(tokens_arr, pos);

    while ((tokens_arr[*pos].node_type == OP && tokens_arr[*pos].arg.op == MUL) ||
           (tokens_arr[*pos].node_type == OP && tokens_arr[*pos].arg.op == DIV))
    {
        syntax_node_t* op = &tokens_arr[*pos];
        (*pos)++;

        syntax_node_t* val2 = GetFactor(tokens_arr, pos);

        op->left = val;
        op->right = val2;
        val = op;
    }

    return val;
}

syntax_node_t* GetFactor( syntax_node_t* tokens_arr, size_t* pos )
{
    assert(tokens_arr);

    syntax_node_t* val = NULL;

    if (tokens_arr[*pos].node_type == OP && tokens_arr[*pos].arg.op == LB)
    {
        (*pos)++;
        val = GetComparison(tokens_arr, pos);
        assert(tokens_arr[*pos].node_type == OP && tokens_arr[*pos].arg.op == RB);
        (*pos)++;
    }
    else if (tokens_arr[*pos].node_type == OP && tokens_arr[*pos].arg.op == OP_SQRT)
    {
        val = &tokens_arr[*pos];
        (*pos)++;
        val->right = GetComparison(tokens_arr, pos);
    }
    else
    {
        val = TryGetVariable(tokens_arr, pos);
        if (val == NULL)
        {
            val = TryGetNumber(tokens_arr, pos);
            if (val == NULL)
                SyntaxError(pos);
        }
    }

    return val;
}

syntax_node_t* TryGetNumber( syntax_node_t* tokens_arr, size_t* pos )
{
    assert(tokens_arr);

    if (tokens_arr[*pos].node_type == CNST)
    {
        (*pos)++;
        return &tokens_arr[*pos - 1];
    }

    return NULL;
}

syntax_node_t* TryGetVariable( syntax_node_t* tokens_arr, size_t* pos )
{
    assert(tokens_arr);

    if (tokens_arr[*pos].node_type == VAR)
    {
        (*pos)++;
        return &tokens_arr[*pos - 1];
    }

    return NULL;
}

[[noreturn]] void SyntaxError( size_t* pos )
{
    fprintf(stderr, "Syntax error on {%zu} position\n", *pos);
    abort();
}
