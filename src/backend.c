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
                    size_t current_label = *next_label;
                    TranslateNodeToAsm(node->left, next_label);
                    ASM("PUSH 0\n");
                    ASM("JBE : if_not_%zu\n", current_label);
                    (*next_label)++;
                    TranslateNodeToAsm(node->right, next_label);
                    ASM(": if_not_%zu\n", current_label);
                    break;
                }
                case WHILE:
                {
                    size_t current_label = *next_label;

                    TranslateNodeToAsm(node->left, next_label);
                    ASM("PUSH 0\n");
                    ASM("JBE : while_false_%zu\n", current_label);
                    ASM(": while_true_%zu\n", current_label);
                    (*next_label)++;
                    TranslateNodeToAsm(node->right, next_label);

                    TranslateNodeToAsm(node->left, next_label);
                    ASM("PUSH 0\n");
                    ASM("JA : while_true_%zu\n", current_label);

                    ASM(": while_false_%zu\n", current_label);
                    break;
                }
                case OP_MORE:
                {
                    size_t current_label = *next_label;

                    TranslateNodeToAsm(node->left, next_label);
                    TranslateNodeToAsm(node->right, next_label);
                    ASM("JBE : not_more_%zu      ; start comparison\n", current_label);
                    ASM("PUSH 1                  ; 1 - if more\n");

                    ASM("PUSH 0\n");
                    ASM("PUSH 0\n");
                    ASM("JE : exit_more_%zu\n", current_label);
                    ASM(": not_more_%zu\n", current_label);
                    ASM("PUSH 0                  ; 0 - if not more\n");
                    ASM(": exit_more_%zu         ; end comparison\n", current_label);
                    (*next_label)++;
                    break;
                }
                case OP_LESS:
                {
                    size_t current_label = *next_label;

                    TranslateNodeToAsm(node->left, next_label);
                    TranslateNodeToAsm(node->right, next_label);
                    ASM("JAE : not_less_%zu      ; start_comparison\n", current_label);
                    ASM("PUSH 1                  ; 1 - if less\n");

                    ASM("PUSH 0\n");
                    ASM("PUSH 0\n");
                    ASM("JE : exit_less_%zu\n", current_label);
                    ASM(": not_less_%zu\n", current_label);
                    ASM("PUSH 0                  ; 0 - if not less\n");
                    ASM(": exit_less_%zu         ; end_comparison\n", current_label);
                    (*next_label)++;
                    break;
                }
                case OP_EQUAL:
                {
                    size_t current_label = *next_label;

                    TranslateNodeToAsm(node->left, next_label);
                    TranslateNodeToAsm(node->right, next_label);
                    ASM("JNE : not_equal_%zu     ; start comparison\n", current_label);
                    ASM("PUSH 1                  ; 1 - if equal\n");

                    ASM("PUSH 0\n");
                    ASM("PUSH 0\n");
                    ASM("JE : exit_equal_%zu\n", current_label);
                    ASM(": not_equal_%zu\n", current_label);
                    ASM("PUSH 0                  ; 0 - if not equal\n");
                    ASM(": exit_equal_%zu        ; end comparison\n", current_label);
                    (*next_label)++;
                    break;
                }
                case OP_NEQUAL:
                {
                    size_t current_label = *next_label;

                    TranslateNodeToAsm(node->left, next_label);
                    TranslateNodeToAsm(node->right, next_label);
                    ASM("JE : not_not_equal_%zu     ; start comparison\n", current_label);
                    ASM("PUSH 1                     ; 1 - if not equal\n");

                    ASM("PUSH 0\n");
                    ASM("PUSH 0\n");
                    ASM("JE : exit_nequal_%zu\n", current_label);
                    ASM(": not_not_equal_%zu\n", current_label);
                    ASM("PUSH 0                  ; 0 - if equal\n");
                    ASM(": exit_nequal_%zu       ; end comparison\n", current_label);
                    (*next_label)++;
                    break;
                }
                case OP_OUT:
                    TranslateNodeToAsm(node->right, next_label);
                    ASM("OUT\n");
                    break;
                case OP_SQRT:
                    TranslateNodeToAsm(node->right, next_label);
                    ASM("SQRT\n");
                    break;
                case OP_ABORT:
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
