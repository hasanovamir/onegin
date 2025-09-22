#include "onegin.h"

enum func_status creat_line_array (struct func_parametrs* data)
{
    RETURN_IF_ERR (data == NULL, "the data was not passed to the function", data, STATUS_DATA_TRANSMITION_ERR);

    count_num_of_lines (data);
    RETURN_IF_ERR (data->num_of_lines == 0, "incorrect operation of the count_num_of_lines", data, STATUS_COUNT_NUM_OF_LINES_ERR);

    data->line_array = (char**)calloc (data->num_of_lines, sizeof (char*));// there is need to my_assert
    MYASSERT (data->line_array == NULL, "no mem to line array", data);

    int status_of_filling_line_array = filling_line_array (data);
    RETURN_IF_ERR (status_of_filling_line_array != 0, "no filled line array", data, STATUS_FILLING_LINE_AR_ERR);

    return STATUS_CORRECT_OPERATION;
}


enum func_status count_num_of_lines (struct func_parametrs* data)
{
    RETURN_IF_ERR (data == NULL, "the data was not passed to the function", data, STATUS_DATA_TRANSMITION_ERR);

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

    return STATUS_CORRECT_OPERATION;
}


enum func_status filling_line_array (struct func_parametrs* data)
{
    RETURN_IF_ERR (data == NULL, "the data was not passed to the function", data, STATUS_DATA_TRANSMITION_ERR);

    char* help_pointer = data->elements_array;

    for (int i = 0; i < data->num_of_lines; i++)
    {
        (data->line_array)[i] = help_pointer;
        help_pointer = strchr (help_pointer, '\n') + 1;
    }

    return STATUS_CORRECT_OPERATION;
}