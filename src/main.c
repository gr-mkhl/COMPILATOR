#include <stdio.h>

#include "log.h"
#include "tools.h"
#include "tokenizer.h"
#include "parser.h"
#include "backend.h"

int main()
{
    STARTLOG()

    file_data_t input_file = {};
    ReadTextFromFileToBuffer("programm.txt", &input_file);


    tokens_t code_tokens = TokenizeCodeText(input_file.buffer, (size_t)input_file.text_size);

    for (size_t i = 0; i < code_tokens.num_of_tokens; i++)
    {
        GraphDumpSyntaxTree(&code_tokens.tokens_arr[i]);
    }

    syntax_node_t* root = SyntaxAnalyzer(&code_tokens);

    GraphDumpSyntaxTree(root);

    DumpVarNameTable();
    TranslateASTtoAsm("programm.asm", root);

    DestroySyntaxTokenTree(&code_tokens);
    DestroyFileDataStruct(&input_file);

    ENDLOG()
    return 0;
}
