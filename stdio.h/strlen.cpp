#include <stdio.h>

int STRLEN(char *str); //колво симолов в строке strchr, strncpy, strcat, strncat, fgets, strdup, getline

int main()
{
    char str[256] = "";
    scanf("%s", &str);

    int len = STRLEN(str);
    printf("%d", len);
}


int STRLEN(char *str)
{
    int s = 0;

    for(int i = 0; str[i] != '\0'; ++i)
    s = i;

    return s + 1;
}