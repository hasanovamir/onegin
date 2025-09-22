#include "onegin.h"

int main (void)
{
    struct func_parametrs data = {};
    struct func_parametrs* pointer = &data;
    
    enum func_status open_status = open_R_file (&data);
    RETURN_IF_ERR (open_status != STATUS_CORRECT_OPERATION, "incorrect operation of open_R_file", pointer, STATUS_OPEN_RFILE_ERR);

    enum func_status line_array_status = creat_line_array (&data);
    RETURN_IF_ERR (line_array_status != STATUS_CORRECT_OPERATION, "incorrect operation of creat_line array", pointer, STATUS_CREATE_LINE_AR_ERR);

    enum func_status sort_status = booble_sort (&data);
    RETURN_IF_ERR (sort_status != STATUS_CORRECT_OPERATION, "incorrect operation of booble_sort", pointer, STATUS_BOOBLE_SORT_ERR);
    
    enum func_status open_R_file_status = open_W_file (&data);
    RETURN_IF_ERR (open_R_file_status != STATUS_CORRECT_OPERATION, "incorrect operation of open_R_file", pointer, STATUS_OPEN_W_FILE_ERR);

    enum func_status clean_status = clean_mem (&data);
    RETURN_IF_ERR (clean_status != STATUS_CORRECT_OPERATION, "incorrect operation of clean_mem", pointer, STATUS_CLEAN_MEM_ERR);

    return STATUS_CORRECT_OPERATION;
}