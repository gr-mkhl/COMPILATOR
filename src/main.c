#include <stdio.h>

#include "log.h"
#include "tools.h"
#include "tokenizer.h"
#include "parser.h"
#include "backend.h"

int main()
{

    file_data_t input_file = {};
    ReadTextFromFileToBuffer("programm.txt", &input_file);


    tokens_t code_tokens = TokenizeCodeText(input_file.buffer, (size_t)input_file.text_size);

    syntax_node_t* root = SyntaxAnalyzer(&code_tokens);

    GraphDumpSyntaxTree(root);

    DumpVarNameTable();
    TranslateASTtoAsm("programm.asm", root);

    DestroySyntaxTokenTree(&code_tokens);
    DestroyFileDataStruct(&input_file);

    return 0;
}
