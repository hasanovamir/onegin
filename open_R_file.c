#include "onegin.h"

func_status open_R_file (struct func_parametrs* data)
{
    if (data == NULL)
        MYASSERT (STATUS_DATA_TRANSMITION_ERR,;);

    struct files file = {};

    file.r_file = fopen ("onegin.txt", "r");
    EXIT_IF_ERR (file.r_file == NULL, "readable file cant open");

    struct stat statistic = {};
    stat ("onegin.txt", &statistic);
    data->num_of_el = statistic.st_size;

    MYASSERT (creat_el_array (data),;);

    data->readed_val = (int)fread (data->elements_array, sizeof (char), data->num_of_el, file.r_file);

    MYASSERT (add_nstrsym_to_end (data),;);
    
    fclose (file.r_file);

    return STATUS_CORRECT_OPERATION;
}


func_status creat_el_array (struct func_parametrs* data)
{
    if (data == NULL)
        MYASSERT (STATUS_DATA_TRANSMITION_ERR,;);

    data->elements_array = (char*)calloc ((data->num_of_el), sizeof (char));
    EXIT_IF_ERR (data->elements_array == NULL, "NO MEM TO EL_ARRAY");

    return STATUS_CORRECT_OPERATION;
}


func_status add_nstrsym_to_end (struct func_parametrs* data)
{
    if (data == NULL)
        MYASSERT (STATUS_DATA_TRANSMITION_ERR,;);

    if ((data->readed_val) > 0 && data->elements_array[(data->readed_val) - 1] != '\n')
    {
        data->elements_array[data->readed_val] = '\n';
        data->readed_val++;
    }

    return STATUS_CORRECT_OPERATION;
}