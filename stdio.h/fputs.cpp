#include <stdio.h>

int main()

{
    char str[256] = "";
    scanf("%s", &str);
    int i = 0;

    char *name = "textic.dat";

    FILE *fp = fopen(name, "w");

    size_t S = sizeof(str);

    fwrite(str, sizeof str[0], S, fp);


    fclose(fp);
}

