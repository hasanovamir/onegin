#include "onegin.h"

func_status creat_line_array (struct func_parametrs* data)
{
    if (data == NULL)
        MYASSERT (STATUS_DATA_TRANSMITION_ERR,;);

    MYASSERT (count_num_of_lines (data),;);
    
    data->line_array = (char**)calloc (data->num_of_lines, sizeof (char*));// there is need to my_assert
    EXIT_IF_ERR (data->line_array == NULL, "NO MEM TO LINE_ARRAY");

    MYASSERT (filling_line_array (data),;);

    return STATUS_CORRECT_OPERATION;
}


func_status count_num_of_lines (struct func_parametrs* data)
{
    if (data == NULL)
        MYASSERT (STATUS_DATA_TRANSMITION_ERR,;);

    int i = 0;
    char* help_pointer = data->elements_array;

    do
    {
        help_pointer = strchr (help_pointer, '\n');

        if (help_pointer != NULL)
        {
            i++;
            help_pointer++;
        }
    } while (help_pointer != NULL);

    data->num_of_lines = i;

    if (i == 0)
        MYASSERT (STATUS_COUNT_NUM_OF_LINES_ERR,;);

    return STATUS_CORRECT_OPERATION;
}


func_status filling_line_array (struct func_parametrs* data)
{
    if (data == NULL)
        MYASSERT (STATUS_DATA_TRANSMITION_ERR,;);

    char* help_pointer = data->elements_array;

    for (int i = 0; i < data->num_of_lines; i++)
    {
        (data->line_array)[i] = help_pointer;
        help_pointer = strchr (help_pointer, '\n') + 1;
    }

    for (int i = 0; i < data->num_of_lines; i++)
        if ((data->line_array)[i] == NULL)
            MYASSERT (STATUS_FILLING_LINE_AR_ERR,;);

    return STATUS_CORRECT_OPERATION;
}