#include "syntax_tree.h"

const char* op_name_string[] =
{
    [ADD] = "+",
    [SUB] = "-",
    [MUL] = "*",
    [DIV] = "/",
    [ASSIGN] = "new length is",
    [LB] = "(",
    [RB] = ")",
    [IF] = "if",
    [WHILE] = "play as",
    [BEGIN] = "snake head",
    [END]   = "snake tail",
    [SEMICOLON] = "\\",
    [END_OF_PROG] = "finish game",
    [OPERATOR] = "OP",
    [OP_MORE]  = "longer than",
    [OP_LESS]  = "shorter than",
    [OP_EQUAL] = "as long as",
    [OP_SQRT]  = "sqrt",
    [OP_OUT]   = "shhh",
    [OP_NEQUAL] = "not as long as",
    [OP_ABORT] =  "GAME OVER",
    [OP_START] =  "start new game"
};


syntax_node_t* NewSyntaxNode( type_t new_node_type, arg_value new_value, syntax_node_t* new_left, syntax_node_t* new_right )
{
    syntax_node_t* new_node = (syntax_node_t*) calloc(1, sizeof(syntax_node_t));
    assert(new_node);

    new_node->node_type = new_node_type;

    switch (new_node_type)
    {
        case OP:
            new_node->arg.op = new_value.op;
            break;
        case VAR:
            new_node->arg.var = new_value.var;
            break;
        case CNST:
            new_node->arg.cnst = new_value.cnst;
            break;
        default:
            fprintf(stderr, "wtf, incorrect type of node arg\n");
            assert(0);
    }

    new_node->left  = new_left;
    new_node->right = new_right;

    return new_node;
}

void DestroySyntaxTokenTree( tokens_t* tokens )
{
    assert(tokens);
    assert(tokens->tokens_arr);

    uintptr_t first_arr_address = (uintptr_t)tokens->tokens_arr;
    uintptr_t last_arr_address = (uintptr_t)first_arr_address +
                                 tokens->num_of_tokens * sizeof(syntax_node_t);

    DeleteSyntaxNode(tokens->root, first_arr_address, last_arr_address);
    free(tokens->tokens_arr);
}

void DeleteSyntaxNode( syntax_node_t* node, uintptr_t first, uintptr_t last )
{
    assert(node);

    if (node->left != NULL)
        DeleteSyntaxNode(node->left, first, last);
    if (node->right != NULL)
        DeleteSyntaxNode(node->right, first, last);

    if ((uintptr_t)node < first || (uintptr_t)node > last)
        free(node);
}

void GraphDumpSyntaxTree( syntax_node_t* root )
{
    assert(root);

    char graph_file_name[70] = {};
    char time_buffer[20] = {};
    strcpy(time_buffer, FillTimeForNames());

    #ifdef LOGGING
    snprintf(graph_file_name, 70, "logs/txt/expr_tree_graphviz_code%s.txt", time_buffer);
    #else
    snprintf(graph_file_name, 70, "expr_tree_graphviz_code%s.txt", time_buffer);
    #endif

    FILE* tree_graph = fopen(graph_file_name, "w");
    assert(tree_graph);

    fprintf(tree_graph, "digraph\n");
    fprintf(tree_graph, "{\n");
    fprintf(tree_graph, "rankdir=UD\n");

    DumpSyntaxNode(root, 1, tree_graph);

    fprintf(tree_graph, "}\n");
    fclose(tree_graph);


    char command_buffer[150] = {};

    #ifdef LOGGING
    snprintf(command_buffer, 150, "dot -Tsvg %s -o logs/img/expr_tree_img%s.svg", graph_file_name, time_buffer);
    system(command_buffer);
    snprintf(command_buffer, 150, "<img src = ../img/expr_tree_img%s.svg>", time_buffer);
    Log(command_buffer);
    #else
    snprintf(command_buffer, 150, "dot -Tsvg %s -o expr_tree_img%s.svg", graph_file_name, time_buffer);
    system(command_buffer);
    #endif
}

int DumpSyntaxNode( syntax_node_t* node, size_t rank, FILE* file )
{
    if (node == NULL)
        return 0;

    switch (node->node_type)
    {
        case OP:
            if (node->arg.op == OPERATOR)
                fprintf(file, "{ rank = %zu node%zu [shape = pentagon; style = filled; fillcolor = \"#CFBAF0\"; color = \"#D0BBF1\";\n", rank, (size_t)node);
            else if (node->arg.op == END_OF_PROG)
                fprintf(file, "{ rank = %zu node%zu [shape = star; style = filled; fillcolor = \"#B0C2F2\"; color = \"#B1C3F3\";\n", rank, (size_t)node);
            else if (node->arg.op == OP_MORE || node->arg.op == OP_LESS || node->arg.op == OP_EQUAL)
                fprintf(file, "{ rank = %zu node%zu [shape = diamond; style = filled; fillcolor = \"#FEED8B\"; color = \"#FFEE8C\";\n", rank, (size_t)node);
            else
                fprintf(file, "{ rank = %zu node%zu [shape = circle; style = filled; fillcolor = \"#F67280\"; color = \"#F77381\";\n", rank, (size_t)node);


            fprintf(file, " label = \"%s\nleft: %p\nright: %p\"]; }\n", op_name_string[node->arg.op], node->left, node->right);

            break;
        case VAR:
            fprintf(file,
            "{ rank = %zu node%zu [shape = triangle; style = filled; fillcolor = \"#ACDEAA\"; color = \"#ADDFAB\";\n"
            " label = \"VAR\n%s\n%p\n%p \"]; }\n",
            rank, (size_t)node, node->arg.var.var_name, node->left, node->right);
            break;
        case CNST:
            fprintf(file,
            "{ rank = %zu node%zu [shape = square; style = filled; fillcolor = \"#90DBF4\"; color = \"#91DCF5\";\n"
            " label = \"CONST\n%lg\n%p\n%p \"]; }\n",
            rank, (size_t)node, node->arg.cnst, node->left, node->right);
            break;
        default:
            fprintf(stderr, "wtf, incorrect type of node arg\n");
            assert(0);
    }

    if (DumpSyntaxNode(node->left, rank + 1, file))
        fprintf(file, "node%zu -> node%zu [color = \"#9d9d9d\", weight = 100]\n", (size_t)node, (size_t)node->left);
    if (DumpSyntaxNode(node->right, rank + 1, file))
        fprintf(file, "node%zu -> node%zu [color = \"#9d9d9d\", weight = 100]\n", (size_t)node, (size_t)node->right);

    return 1;
}

