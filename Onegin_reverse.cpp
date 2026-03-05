#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <assert.h>

enum str_cmp
{
    RAVNO = 0,
    NEED_SWAP = 1,
    ALL_GOOD = -1
};

int my_strong_strcmp(const char *str1, const char *str2, int str_len_i, int str_len_ii, int len_i, int len_ii);

long number_of_file();

char* file_pointer_read();

int number_of_lens(char* ptr);

void sort_igent(char** str_str, int middle_str_len_of_txt, int lines_num);

#define $ fprintf (stderr, ">>> MEOW %d\n", __LINE__);

#define _RETURN_IF_ERROR(statement, return_val) \
    if (statement) \
        return return_val

//valgrind// adress sanitizer
int main()

{
    long number_char_in_file = number_of_file();    //количество символов в файле
    
    char *full_txt = file_pointer_read();
    _RETURN_IF_ERROR(full_txt == NULL, 1);
    
    int lines_num = number_of_lens(full_txt);
    assert(lines_num != 0);

    int middle_str_len_of_txt = ((int)number_char_in_file / lines_num) + 20;   //считаем среднюю длину строки + запаска
    
    char **str_str = (char**) calloc((size_t)lines_num, sizeof(char*)); //массив указателей на строки
    assert(str_str != NULL);
    
    lines_num = 0;
    str_str[lines_num] = &full_txt[0];   //загружаем 1 строку
    lines_num = 1;

    for(int i = 0; i < number_char_in_file - 1; ++i)
    {
        if(full_txt[i] == '\0')
        {   
            str_str[lines_num] = &full_txt[i + 1];
            ++lines_num;
        }
    }

    
    sort_igent(str_str, middle_str_len_of_txt, lines_num);

    // for(int i = 0; i < lines_num; ++i)
    //     printf("%s\n", str_str[i]);


    FILE *fp = fopen("Excellent_Onegin_reverse.txt", "w");
    assert(fp != NULL);
      
    for(int i=0; i < lines_num; i++)
    {
        fprintf(fp, "%s\n", str_str[i]);
    }
    fclose(fp);

    free(str_str);
    free(full_txt);

    return 0;
}

int my_strong_strcmp(const char *str1, const char *str2, int str_len_i, int str_len_ii, int len_i, int len_ii)
{
    /////////////////////assert(str1); + if in main

    char *cpy_i = (char*) calloc((size_t)(str_len_i + 1), sizeof(char));
    assert(cpy_i != NULL);

    char *cpy_ii = (char*) calloc((size_t)(str_len_ii + 1), sizeof(char));
    assert(cpy_ii != NULL);

    strcpy(cpy_i, str1);
    strcpy(cpy_ii, str2);

    // for(int i = 0; i < str_len_i && i < str_len_ii; i++)    //удаляем лишние символы, чтобы не портить исходные для вывода
    // {
    //     if(cpy_i[i] < 'A' || cpy_i[i] > 122 || (cpy_i[i] > 90 && cpy_i[i] < 97))//otdelno 989889'90''
    //         cpy_i[i] = 127;
    //     ////double for
    //     if(cpy_ii[i] < 65 || cpy_ii[i] > 122 || (cpy_ii[i] > 90 && cpy_ii[i] < 97))
    //         cpy_ii[i] = 127;    //слепляем весь текст
    // }

    int ret = strcasecmp(cpy_i, cpy_ii);

    if(cpy_i[len_i] > cpy_ii[len_ii])
        ret = 1;
    
    else if(cpy_i[len_i] < cpy_ii[len_ii])
                ret = -1;
            
         else ret = 0;

    free(cpy_i);
    free(cpy_ii);

    return ret;
}

long number_of_file()
{
    struct stat file_info = {};

    if (stat("onegin.txt", &file_info) != 0)
    {
        perror("stat error");
        return 1;
    }

    return (long)file_info.st_size;
}

char* file_pointer_read()//(int *string_number)
{
    long number_char = number_of_file();

    FILE *fp = fopen("onegin.txt", "r");
    assert(fp != NULL);

    char *ptr = (char*) calloc((size_t)(number_char + 2), sizeof(char)); //создаем дин массив из N элементов и переписываем в него файл, 
    assert(ptr != NULL);

    //fread

    int c = 0;
    int i = 0;
    //char *buf = ptr;
    //int line_counter = 0;
    while((c = fgetc(fp)) != EOF)
    {   
        ptr[i] = (char)c;
        if(ptr[i] == '\n')
            ptr[i] = '\0'; 
        
        ++i;
    }
    ptr[i] = '~';

    fclose (fp);

    //*string_number = line_counter;

    return ptr;
}

int number_of_lens(char* ptr)
{
    int lines_num = 1;  ////////////////////////////////////////////////

    for(int i = 0; ptr[i] != '~'; ++i)
    {
        if(ptr[i] == '\0')
            ++lines_num;
    }

    return lines_num;
}

//struct stroka {char *str_start, int str_length}

//hello\0world\0!!!\0 delta указателей = strlen указатели + длирна стрчар

// 3 3 5 1 6

void sort_igent(char** str_str, int middle_str_len_of_txt, int lines_num)
{
    char *cpy = (char*) calloc((size_t)middle_str_len_of_txt, sizeof(char));
    assert(cpy != NULL);

    for(int all_str_need_to_check = 0; all_str_need_to_check < (lines_num - 1); ++all_str_need_to_check)
    {
        for(int i = 0; i < (lines_num - all_str_need_to_check - 1); ++i)  // чтобы все строчки сравнить
        {
            // static int iter = 0;
            // printf("> iteration = %d\n", iter);
            // iter+`+;

            int str_len_i = (int)strlen(str_str[i]);
            int str_len_ii = (int)strlen(str_str[i + 1]);

            int len_i = str_len_i;
            int len_ii = str_len_ii;
            //printf("i = (%d) str_str[%d] = (%s)\n", i, i, str_str[i]);
            while(str_str[i][len_i] == str_str[i + 1][len_ii])
                {
                    --len_i;
                    --len_ii;
                    // printf("in_line_position = (%d)\n", in_line_position);
                }

            switch(my_strong_strcmp(str_str[i], str_str[i + 1], str_len_i, str_len_ii, len_i, len_ii))
            {
                case RAVNO:
            
                    break;

                case NEED_SWAP:
                    cpy = str_str[i];
                    str_str[i] = str_str[i + 1];
                    str_str[i + 1] = cpy;
                    break;

                case ALL_GOOD:

                    break;

                default:
                    break;
            }
        }
    }
}

