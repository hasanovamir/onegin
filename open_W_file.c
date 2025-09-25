#include "onegin.h"

func_status open_W_file (struct func_parametrs* data)
{
    if (data == NULL)
        MYASSERT (STATUS_DATA_TRANSMITION_ERR,;);

    struct files file = {};

    file.w_file = fopen ("sortedtext.txt", "w");
    EXIT_IF_ERR (file.w_file == NULL, "CANNT OPEN WRITABLE FILE");

    MYASSERT (write_to_file (data, &file),;);

    fclose (file.w_file);

    return STATUS_CORRECT_OPERATION;
}


func_status write_to_file (struct func_parametrs* data, struct files* file)
{
    if (data == NULL || file == NULL)
        MYASSERT (STATUS_DATA_TRANSMITION_ERR,;);

    for (int i = 0; i < data->num_of_lines; i++)
    {
        char* new_pos = strchr ((data->line_array)[i], '\n');

        int n = (int)(new_pos - (data->line_array)[i] + 1);

        if (i == data->num_of_lines - 1)
        {
            fwrite( (data->line_array)[i], sizeof (char), n - 1, file->w_file);
            break;
        }

        fwrite( (data->line_array)[i], sizeof (char), n, file->w_file);
    }

    return STATUS_CORRECT_OPERATION;
}


func_status clean_mem (struct func_parametrs data)
{
    free (data.line_array);
    free (data.elements_array);

    return STATUS_CORRECT_OPERATION;
}


const char* strerr(func_status status)
{
    switch (status)
    {
        case STATUS_CLEAN_MEM_ERR:
            return "CLEAN_MEM_ERR";
            break;
        case STATUS_FREAD_ERR:
            return "FREAD_ERR";
            break;
        case STATUS_STAT_ERR:
            return "STAT_ERR";
            break;
        case STATUS_DELETE_EMPHY_LINES_ERR:
            return "DELETE_EMPHY_LINES_ERR";
            break;
        case STATUS_SEARCH_ALPHA_OR_DIGIT_ERR:
            return "SEARCH_ALPHA_OR_DIGIT_ERR";
            break;
        case STATUS_SKIP_USELESS_SYM_ERR:
            return "SKIP_USELESS_SYM_ERR";
            break;
        case STATUS_SWAP_ERR:
            return "SWAP_ERR";
            break;
        case STATUS_CHECK_BOUNDARY_COND_ERR:
            return "CHECK_BOUNDARY_COND_ERR";
            break;
        case STATUS_MY_STRCMP_ERR:
            return "MY_STRCMP_ERR";
            break;
        case STATUS_FILLING_LINE_AR_ERR:
            return "FILLING_LINE_AR_ERR";
            break;
        case STATUS_COUNT_NUM_OF_LINES_ERR:
            return "COUNT_NUM_OF_LINES_ERR";
            break;
        case STATUS_BOOBLE_SORT_ERR:
            return "BOOBLE_SORT_ERR";
            break;
        case STATUS_WRITE_TO_FILE_ERR:
            return "WRITE_TO_FILE_ERR";
            break;
        case STATUS_OPEN_W_FILE_ERR:
            return "OPEN_W_FILE_ERR";
            break;
        case STATUS_CREATE_LINE_AR_ERR:
            return "CREATE_LINE_AR_ERR";
            break;
        case STATUS_ADD_NSTRSYM_ERR:
            return "ADD_NSTRSYM_ERR";
            break;
        case STATUS_CREAT_EL_ARRAY_ERR:
            return "CREAT_EL_ARRAY_ERR";
            break;
        case STATUS_OPEN_RFILE_ERR:
            return "OPEN_R_FILE_ERR";
            break;
        case STATUS_DATA_TRANSMITION_ERR:
            return "DATA_TRANSMITION_ERR";
            break;
        case STATUS_CORRECT_OPERATION:
            return "CORRECT_OPERATION";
            break;
        default:
            return "CORRECT_OPERATION";
            break;
    }
}