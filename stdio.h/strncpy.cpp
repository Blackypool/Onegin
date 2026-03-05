#include <stdio.h>

char* str_n_cpy(char* where, char* str, int size);

int main()
{
    char str[] ="ASDFHJHKKSJJAJSKA";

    int size = 4;

    char where[size + 1];

    char* s = str_n_cpy(where, str, size);

    printf("%s", s);
}

char* str_n_cpy(char* where, char* str, int size)
{
    int i = 0;
    
    while (i < size && str[i] != '\0')
    {
        where[i] = str[i];
        ++i;
    }

    where[size] = '\0';

    return where;
}

