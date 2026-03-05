#include <stdio.h>
#include <stdlib.h>

int STRLEN(char *str);

// fgets()

void main()
{
    char str[] = "";
    scanf("%s", &str);

    printf("%s", str);


    int i = STRLEN(str);

    int *ptr = (int *)calloc(i, sizeof(int));
    // ptr[i] = fgetc()

    printf("%d", ptr[1]);

    free(ptr);
}



int STRLEN(char *str)
{
    int s = 0;

    for(int i = 0; str[i] != '\0'; ++i)
    s = i;

    return s + 1;
}

//пока нету слэш0 считываем строку и заполняем ей массив размер которого задаем через каллок