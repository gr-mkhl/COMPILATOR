#include "backend.h"

FILE* asm_file = NULL;

void TranslateASTtoAsm( const char* filename, syntax_node_t* root )
{
    assert(filename);

    asm_file = fopen(filename, "wb");
    assert(asm_file);

    size_t label_id = 0;
    TranslateNodeToAsm(root, &label_id);

    fclose(asm_file);
}

void TranslateNodeToAsm( syntax_node_t* node, size_t* next_label )
{
    if (node == NULL)
        return;

    switch (node->node_type)
    {
        case CNST:
            ASM("PUSH %lg\n", node->arg.cnst);
            break;
        case VAR:
            ASM("PUSH [%zu]\n", node->arg.var.var_index);
            break;
        case OP:
        {
            switch (node->arg.op)
            {
                case ADD:
                    TranslateNodeToAsm(node->left, next_label);
                    TranslateNodeToAsm(node->right, next_label);
                    ASM("ADD\n");
                    break;

                case SUB:
                    TranslateNodeToAsm(node->left, next_label);
                    TranslateNodeToAsm(node->right, next_label);
                    ASM("SUB\n");
                    break;

                case MUL:
                    TranslateNodeToAsm(node->left, next_label);
                    TranslateNodeToAsm(node->right, next_label);
                    ASM("MUL\n");
                    break;

                case DIV:
                    TranslateNodeToAsm(node->left, next_label);
                    TranslateNodeToAsm(node->right, next_label);
                    ASM("DIV\n");
                    break;

                case ASSIGN:
                    TranslateNodeToAsm(node->right, next_label);
                    ASM("POP [%zu]\n", node->left->arg.var.var_index);
                    break;

                case OPERATOR:
                    TranslateNodeToAsm(node->left, next_label);
                    TranslateNodeToAsm(node->right, next_label);
                    break;

                case IF:
                {
                    char label_name[20] = {};

                    sprintf(label_name, "if_label_%zu", *next_label);
                    TranslateNodeToAsm(node->left, next_label);
                    ASM("PUSH 0\n");
                    ASM("JA : %s\n", label_name);
                    (*next_label)++;
                    TranslateNodeToAsm(node->right, next_label);
                    ASM(": %s\n", label_name);
                    break;
                }
                case END_OF_PROG:
                    ASM("HLT\n");
                    break;
                default:
                    fprintf(stderr, "Translation error. Incorrect operator: %d\n", node->arg.op);
                    assert(0);
                    break;
            }
            break;
        }
        default:
            fprintf(stderr, "Translation error. Incorrect node type: %d\n", node->node_type);
            assert(0);
            break;
    }
}
