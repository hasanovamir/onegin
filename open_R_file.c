#include "onegin.h"

enum func_status open_R_file (struct func_parametrs* data)
{
    RETURN_IF_ERR (data == NULL, "the data was not passed to the function", data, STATUS_DATA_TRANSMITION_ERR);

    data->readable_file = fopen ("onegin.txt", "r");
    MYASSERT (data->readable_file == NULL, "readable file didnt open", data);

    struct stat statistic = {};
    int stat_return_val = stat ("onegin.txt", &statistic);
    RETURN_IF_ERR (stat_return_val == -1, "incorrect operation of the stat", data, STATUS_STAT_ERR);

    data->num_of_el = statistic.st_size;

    creat_el_array (data);
    MYASSERT (data->elements_array == NULL, "no mem to el array", data);

    data->readed_val = (int)fread (data->elements_array, sizeof (char), data->num_of_el, data->readable_file);
    RETURN_IF_ERR (data->readed_val == 0, "incorrect operation of the fread", data, STATUS_FREAD_ERR);

    int add_nsym_status = add_nstrsym_to_end (data);
    RETURN_IF_ERR (add_nsym_status != 0, "incorrect operation of the add_nstrsym_to_end", data, STATUS_ADD_NSTRSYM_ERR);
    
    fclose (data->readable_file);

    return STATUS_CORRECT_OPERATION;
}


enum func_status creat_el_array (struct func_parametrs* data)
{
    RETURN_IF_ERR (data == NULL, "the data was not passed to the function", data, STATUS_DATA_TRANSMITION_ERR);

    data->elements_array = (char*)calloc ((data->num_of_el), sizeof (char));
    MYASSERT (data->elements_array == NULL, "no memory allocated to elements array", data);

    return STATUS_CORRECT_OPERATION;
}


enum func_status add_nstrsym_to_end (struct func_parametrs* data)
{
    RETURN_IF_ERR (data == NULL, "the data was not passed to the function", data, STATUS_DATA_TRANSMITION_ERR);

    if ((data->readed_val) > 0 && data->elements_array[(data->readed_val) - 1] != '\n')
    {
        data->elements_array[data->readed_val] = '\n';
        data->readed_val++;
    }

    return STATUS_CORRECT_OPERATION;
}