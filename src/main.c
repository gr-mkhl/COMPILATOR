#include <stdio.h>

#include "log.h"
#include "tools.h"
#include "tokenizer.h"
#include "parser.h"

int main()
{
    STARTLOG()
    file_data_t input_file = {};
    ReadTextFromFileToBuffer("programm.txt", &input_file);
    const char* text_buffer = input_file.buffer;
    const size_t text_len = (size_t)input_file.text_size;

    tokens_t code_tokens = TokenizeCodeText(text_buffer, text_len);

    syntax_node_t* root = SyntaxAnalyzer(&code_tokens);

    GraphDumpSyntaxTree(root);

    DestroySyntaxTokenTree(&code_tokens);
    DestroyFileDataStruct(&input_file);
    ENDLOG()
    return 0;
}
