#include "syntax_tree.h"

const char* op_name_string[] =
{
    [ADD] = "+",
    [SUB] = "-",
    [MUL] = "*",
    [DIV] = "/",
    [ASSIGN] = "=",
    [LB] = "(",
    [RB] = ")",
    [IF] = "if",
    [WHILE] = "while",
    [BEGIN] = "begin",
    [END]   = "end",
    [SEMICOLON] = ";",
    [END_OF_PROGRAMM] = "$"
};


// syntax_node_t* NewSyntaxNode( type_t new_node_type, arg_value new_value,
//                               syntax_node_t* new_left, syntax_node_t* new_right )
// {
//     syntax_node_t* new_node = (syntax_node_t*) calloc(1, sizeof(syntax_node_t));
//     assert(new_node);
//
//     new_node->node_type = new_node_type;
//
//     switch (new_node_type)
//     {
//         case OP:
//             new_node->arg.op = new_value.op;
//             break;
//         case VAR:
//             new_node->arg.var = new_value.var;
//             break;
//         case CNST:
//             new_node->arg.cnst = new_value.cnst;
//             break;
//         default:
//             fprintf(stderr, "wtf, incorrect type of node arg\n");
//             assert(0);
//     }
//
//     new_node->left  = new_left;
//     new_node->right = new_right;
//
//     return new_node;
// }
//
// syntax_node_t* CopySyntaxTree( syntax_node_t* node )
// {
//     if (node == NULL)
//         return NULL;
//
//     syntax_node_t* copy_node  = NewSyntaxNode(node->node_type, node->arg,
//                               CopySyntaxTree(node->left), CopySyntaxTree(node->right));
//
//     return copy_node;
// }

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
            fprintf(file,
            "{ rank = %zu node%zu [shape = circle; style = filled; fillcolor = \"#F67280\"; color = \"#F77381\";\n"
            " label = \"%s\nleft: 0x%p\nright: 0x%p\"]; }\n",
            rank, (size_t)node, op_name_string[node->arg.op], node->left, node->right);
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

// void MakeOneVarExprTree( syntax_node_t** node, var_name var,
//                          double* var_arr, size_t var_arr_size )
// {
//     assert(node);
//     assert(*node);
//     assert(var_arr);
//
//     if ((*node)->left  != NULL)
//         MakeOneVarExprTree(&((*node)->left),  var, var_arr, var_arr_size);
//     if ((*node)->right != NULL)
//         MakeOneVarExprTree(&((*node)->right), var, var_arr, var_arr_size);
//
//     if ((*node)->node_type == VAR && (*node)->arg.var != var)
//     {
//         if ((*node)->arg.var >= var_arr_size)
//         {
//             fprintf(stderr, "incorrect variable\n");
//             assert(0);
//         }
//         else
//         {
//             syntax_node_t* temp = _CNST(var_arr[(*node)->arg.var]);
//             DeleteExprNode(*node);
//             *node = temp;
//         }
//     }
// }

// double CalcExprTree( syntax_node_t* node, double* var_arr, size_t var_arr_size )
// {
//     assert(node);
//
//     double val_left = NAN;
//     double val_right = NAN;
//
//     if (node->left != NULL)
//         val_left  = CalcExprTree(node->left, var_arr, var_arr_size);
//     if (node->right != NULL)
//         val_right = CalcExprTree(node->right, var_arr, var_arr_size);
//
//     switch (node->node_type)
//     {
//         case CNST:
//             ON_LOG(LOG("%lg", node->arg.cnst))
//             return node->arg.cnst;
//
//         case VAR:
//             if (node->arg.var >= var_arr_size)
//             {
//                 fprintf(stderr, "incorrect variable\n");
//                 assert(0);
//             }
//             ON_LOG(LOG("%lg", var_arr[node->arg.var]))
//             return var_arr[node->arg.var];
//
//         case OP:
//             switch (node->arg.op)
//             {
//                 case ADD:
//                     return val_left + val_right;
//                 case SUB:
//                     return val_left - val_right;
//                 case MUL:
//                     return val_left * val_right;
//                 case DIV:
//                     return val_left / val_right;
//                 case POW:
//                     return pow(val_left, val_right);
//                 case LOG:
//                     return log(val_right) / log(val_left);
//                 default:
//                     fprintf(stderr, "incorrect operation\n");
//                     assert(0);
//             }
//         case UOP:
//             switch (node->arg.uop)
//             {
//                 case SIN:
//                     return sin(val_right);
//                 case COS:
//                     return cos(val_right);
//                 case TG:
//                     return tan(val_right);
//                 case CTG:
//                     return 1 / tan(val_right);
//                 case ARCSIN:
//                     return asin(val_right);
//                 case ARCCOS:
//                     return acos(val_right);
//                 case ARCTG:
//                     return atan(val_right);
//                 case ARCCTG:
//                     return M_PI / 2 - asin(val_right);
//                 case LN:
//                     return log(val_right);
//                 default:
//                     fprintf(stderr, "incorrect unary operation\n");
//                     assert(0);
//             }
//         default:
//             fprintf(stderr, "wtf, incorrect type of node arg\n");
//             assert(0);
//     }
//
//     fprintf(stderr, "something gone wrong\n");
//     return NAN;
// }

// void DeleteSyntaxTree( syntax_node_t* root )
// {
//     assert(node);
//     DeleteExprNode(root);
// }
//
// void DeleteSyntaxNode( syntax_node_t* node )
// {
//     assert(node);
//
//     if (node->left != NULL)
//         DeleteExprNode(node->left);
//     if (node->right != NULL)
//         DeleteExprNode(node->right);
//     free(node);
// }



