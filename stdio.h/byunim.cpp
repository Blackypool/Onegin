#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    // выделяем память для одного объекта int
    int *ptr = calloc(1, sizeof(int));
    if(ptr)
    {
        // получаем значение по умолчанию - 0
        printf("Initial value: %d", *ptr);  // Initial value: 0
        // устанавливаем новое значение
        *ptr = 15;
        // получаем новое значение
        printf("New value: %d", *ptr);      // New value: 15
    }
 
    free(ptr);
    return 0;
}