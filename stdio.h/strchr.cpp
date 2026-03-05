#include <stdio.h>
#include <string.h>

char *STRCHR (const char *str, const char* chr);

int main()
{
    const char str[] = "SDABC";

    const char* chr = "B";

    char *s = STRCHR(str, chr);

    printf("%s", s);

}

// h e l l o w o r l d
char *STRCHR (const char *str, const char chr)
{
    int i = 0;

    while(str[i] != '\0')
    {
        if(str[i] == chr)
            return (char *)&(str[i]);

        ++i;
    }
    return NULL;
}

