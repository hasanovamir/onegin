#include "onegin.h"

enum func_status open_W_file (struct func_parametrs* data)
{
    RETURN_IF_ERR (data == NULL, "the data was not passed to the function", data, STATUS_DATA_TRANSMITION_ERR);

    data->writable_file = fopen ("sortedtext.txt", "w");
    MYASSERT (data->writable_file == NULL, "cant open writable file", data);

    int status_of_writing_to_file = write_to_file (data);
    RETURN_IF_ERR (status_of_writing_to_file != 0, "incorrect operation of the write_to_file", data, STATUS_WRITE_TO_FILE_ERR);

    fclose (data->writable_file);

    return STATUS_CORRECT_OPERATION;
}


enum func_status write_to_file (struct func_parametrs* data)
{
    RETURN_IF_ERR (data == NULL, "the data was not passed to the function", data, STATUS_DATA_TRANSMITION_ERR);

    for (int i = 0; i < data->num_of_lines; i++)
    {
        char* new_pos = strchr ((data->line_array)[i], '\n');

        int n = (int)(new_pos - (data->line_array)[i] + 1);

        if (i == data->num_of_lines - 1)
        {
            fwrite( (data->line_array)[i], sizeof (char), n - 1, data->writable_file);
            break;
        }

        fwrite( (data->line_array)[i], sizeof (char), n, data->writable_file);
    }

    return STATUS_CORRECT_OPERATION;
}


enum func_status clean_mem (struct func_parametrs* data)
{
    free (data->line_array);
    free (data->elements_array);

    return STATUS_CORRECT_OPERATION;
}