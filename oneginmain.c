#include "onegin.h"

int main (void)
{
    // EXIT_SUCCESS;
    // EXIT_FAILURE;

    struct func_parametrs data = {};
    
    MYASSERT (open_R_file (&data), clean_mem (data));

    MYASSERT (creat_line_array (&data), clean_mem (data));
 
    MYASSERT (booble_sort (&data), clean_mem (data));

    MYASSERT (open_W_file (&data), clean_mem (data));

    MYASSERT (clean_mem (data), clean_mem (data));

    return 0;
}