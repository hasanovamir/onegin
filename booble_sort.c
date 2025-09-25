#include "onegin.h"

func_status booble_sort (struct func_parametrs* data)
{
    if (data == NULL)
        MYASSERT (STATUS_DATA_TRANSMITION_ERR,;);

    int status = 0;

    while (status != 1)
    {
        status = 1;

        for (int i = 0; i < (data->num_of_lines) - 1; i++)
        {
            if (my_strcmp((data->line_array)[i], (data->line_array)[i + 1]) > 0)
            {
                MYASSERT (swap ((data->line_array) + i, (data->line_array) + i + 1),;);

                status = 0;
            }
        }
    }
    
    MYASSERT (delete_empty_lines (data),;);

    return STATUS_CORRECT_OPERATION;
}


int my_strcmp (char* str1, char* str2)
{
    if (str1 == NULL || str2 == NULL)
    {
        fprintf (stderr, "DATA_TRANSMITION_ERR in func my_strcmp");
        exit (1);
    }

    int status_of_boundary_cond = 0;
    if ((status_of_boundary_cond = check_boundary_cond (*str1, *str2)) != NOONEEND)
        return status_of_boundary_cond;

    str1 = search_alpha_or_digit (str1);
    str2 = search_alpha_or_digit (str2);

    while (1)
    {
        str1 = skip_useless_sym (str1);
        str2 = skip_useless_sym (str2);

        if (tolower (*str1) == tolower (*str2))
        {
            if (*str1 == '\n' && *str2 == '\n')
                return 0;

            str1++;
            str2++;
        }
        else 
            return tolower (*str1) - tolower (*str2);
    }
}


func_status swap (char** str1, char** str2)
{
    if (str1 == NULL || str2 == NULL)
        MYASSERT (STATUS_SWAP_ERR,;);

    char* help_pointer = NULL;

    help_pointer = *str1;
    *str1 = *str2;
    *str2 = help_pointer;

    return STATUS_CORRECT_OPERATION;
}


is_boundary_cond check_boundary_cond (char sym_1, char sym_2)
{
    if (sym_1 == '\n' && sym_2 != '\n')
        return LEFTEND;
    if (sym_2 == '\n' && sym_1 != '\n')
        return RIGHTEND;
    if (sym_1 == '\n' && sym_2 == '\n')
        return BOTHEND;

    return NOONEEND;
}


char* skip_useless_sym (char* str)
{
    while (!isalpha (*str) && !isdigit (*str) && !isspace (*str))
        str++;

    return str;
}


char* search_alpha_or_digit (char* str)
{
    while (!isalpha (*str) && !isdigit (*str))
        str++;

    return str;
}


func_status delete_empty_lines (struct func_parametrs* data)
{
    if (data == NULL)
        MYASSERT (STATUS_DATA_TRANSMITION_ERR,;);

    while ((data->line_array)[data->num_of_lines - 1][0] == '\n')
    {
        data->readed_val -= 1;
        data->num_of_lines -=1;
    }    

    return STATUS_CORRECT_OPERATION;
}