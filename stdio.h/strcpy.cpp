#include <stdio.h>

char STRCPY(char str[], char source[]);

int main()

{
    char str[256] = "";
    char source[256] = "";

    scanf("%s", &str);

    char s = STRCPY(str, source);

    printf("%s", s);


}


char STRCPY(char str[], char source[])

{
    int i = 0;
    while(str[i] != '\0')
        source[i] = str[i];

    return source[i];
}

