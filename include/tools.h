#ifndef _TOOLS_H_
#define _TOOLS_H_

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <assert.h>
#include <ctype.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

struct file_data_t
{
    int file_stream;
    long file_size;
    ssize_t text_size;
    size_t num_of_strings;
    char* buffer;
    char** index;
    char filename[200];
};

#define ARR_LEN(array) ((sizeof(array)) / (sizeof(array[0])))


void ReadTextFromFileToBuffer( const char* filename, file_data_t* file );
void DestroyFileDataStruct( file_data_t* file );
void SetFileName( file_data_t* file, const char* filename );
char* PrepareBuffer( file_data_t* file );
int ReadFromFile( file_data_t* file );
size_t CountStrings( file_data_t* file );
void SplitStrings( file_data_t* file );
void CleanBuffer();

enum SIGNS {UNDEF = -67, LESS = -1, EQUAL = 0, MORE = 1};
int CompareDoubles( const double a, const double b );
int IsZero( const double a );
unsigned int factorial( unsigned int n );
int IsAlphaOrUnderscore( int symb );

#endif
