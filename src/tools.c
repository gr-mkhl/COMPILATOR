#include "tools.h"

void SetFileName( file_data_t* file, const char* filename )
{
    assert(file);
    assert(filename);

    char* set_file_status = strcpy(file->filename, filename);
    assert(set_file_status);

    return;
}

char* PrepareBuffer( file_data_t* file )
{
    assert(file);

    struct stat my_file = {};

    int stat_status = stat(file->filename, &my_file);
    assert(stat_status != -1);

    file->file_size = my_file.st_size;

    file->buffer = (char*) calloc((size_t)(file->file_size + 1), sizeof(char));
    assert(file->buffer);

    file->buffer[file->file_size] = '\0';

    return file->buffer;
}

int ReadFromFile( file_data_t* file )
{
    if (file == NULL)
        return -1;

    file->file_stream = open(file->filename, O_RDONLY);
    assert(file->file_stream != -1);

    file->text_size = read(file->file_stream, file->buffer, (size_t)file->file_size);
    assert(file->text_size > 0);

    int close_status = close(file->file_stream);
    assert(close_status != -1);

    file->buffer[file->text_size] = '\0';

    return 0;
}

void ReadTextFromFileToBuffer( const char* filename, file_data_t* file )
{
    SetFileName(file, filename);
    PrepareBuffer(file);
    ReadFromFile(file);
}

void DestroyFileDataStruct( file_data_t* file )
{
    if (file->index != NULL)
        free(file->index);

    if (file->buffer != NULL)
        free(file->buffer);
}

int IsAlphaOrUnderscore( int symb )
{
    return (isalpha(symb) || symb == '_');
}

size_t CountStrings( file_data_t* file )
{
    assert(file);
    assert(file->buffer);

    char* buffer_ptr = file->buffer;

    size_t i = 0, n_strings = 0;

    while (buffer_ptr[i] != '\0')
    {
        if (buffer_ptr[i] == '\n')
        {
            buffer_ptr[i] = '\0';
            n_strings++;
        }
        i++;
    }
    file->num_of_strings = n_strings;

    return n_strings;
}

void SplitStrings( file_data_t* file )
{
    assert(file);

    char** index_ptr = (char**)calloc(file->num_of_strings, sizeof(char*));
    assert(index_ptr);

    index_ptr[0] = file->buffer;
    char* buffer_ptr = file->buffer;
    size_t n_strings = file->num_of_strings;

    size_t str_index = 1;
    size_t i = 0;
    while (str_index < n_strings)
    {
        if (buffer_ptr[i] == '\0')
            index_ptr[str_index++] = &buffer_ptr[i + 1];
        i++;
    }

    file->index = index_ptr;

    return;
}

void CleanBuffer()
{
    int n = 0;

    while ((n = getchar()) != '\n' && n != EOF)
        continue;
    return;
}

#define EPS 1E-8

int CompareDoubles( const double a, const double b )
{
    if (isnan(a) == 1 || isnan(b) == 1)
        return UNDEF;
    if ((a - b) > EPS)
        return MORE;
    else if ((a - b) < -EPS)
        return LESS;
    else if ((a - b) < EPS)
        return EQUAL;
    return UNDEF;
}

int IsZero( const double a )
{
    return CompareDoubles(a, 0) == EQUAL;
}

unsigned int factorial( unsigned int n )
{
    unsigned int i = 1;

    for (unsigned int j = 1; j <= n; j++)
    {
        i *= j;
    }

    return i;
}
