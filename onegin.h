#ifndef ONEGIN_H
#define ONEGIN_H

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <sys/stat.h>
#include <assert.h>
//cleanup

// #define ERRCASE(enum) эту хуйню я кстати не понял
//     case enum:
//         enum

#define EXIT_IF_ERR(cond, errstr)\
 if (cond)\
    {\
        printf (errstr);\
        exit (1);\
    }

struct func_parametrs 
{
    int num_of_el;
    int num_of_lines;
    int readed_val;
    char* elements_array;
    char** line_array;
};

struct files 
{
    FILE* r_file;
    FILE* w_file;
};

enum is_boundary_cond 
{
    NOONEEND = -2,
    LEFTEND  =  1,
    BOTHEND  =  0,
    RIGHTEND = -1
};

typedef enum
{
    STATUS_CLEAN_MEM_ERR = -19,   
    STATUS_FREAD_ERR = -18,
    STATUS_STAT_ERR = -17,
    STATUS_DELETE_EMPHY_LINES_ERR = -16,
    STATUS_SEARCH_ALPHA_OR_DIGIT_ERR = -15,
    STATUS_SKIP_USELESS_SYM_ERR = -14,
    STATUS_SWAP_ERR = -13,
    STATUS_CHECK_BOUNDARY_COND_ERR = -12,
    STATUS_MY_STRCMP_ERR = -11,
    STATUS_FILLING_LINE_AR_ERR = -10,
    STATUS_COUNT_NUM_OF_LINES_ERR = -9,
    STATUS_BOOBLE_SORT_ERR = -8,
    STATUS_WRITE_TO_FILE_ERR = -7,
    STATUS_OPEN_W_FILE_ERR = -6,
    STATUS_CREATE_LINE_AR_ERR = -5,
    STATUS_ADD_NSTRSYM_ERR = -4,
    STATUS_CREAT_EL_ARRAY_ERR = -3,
    STATUS_OPEN_RFILE_ERR = -2,
    STATUS_DATA_TRANSMITION_ERR = -1,
    STATUS_CORRECT_OPERATION = 0

}func_status;

#ifdef NDEBUG
#define MYASSERT(status, action) do \
{\
    func_status _status_val_ = status;\
    if (_status_val_)\
    {\
        fprintf(stderr, "%s in %s: line :%d func:%s\n", strerr(_status_val_), __FILE__, __LINE__, __PRETTY_FUNCTION__);\
        action;\
        return _status_val_;\
    }\
} while (0)
#else
    #define MYASSERT(status, action) status; action;
#endif

func_status open_R_file (struct func_parametrs* data);
func_status creat_el_array (struct func_parametrs* data);
func_status add_nstrsym_to_end (struct func_parametrs* data);
func_status creat_line_array (struct func_parametrs* data);
func_status open_W_file (struct func_parametrs* data);
func_status write_to_file (struct func_parametrs* data, struct files* file);
func_status booble_sort (struct func_parametrs* data);
func_status count_num_of_lines (struct func_parametrs* data);
func_status filling_line_array (struct func_parametrs* data);
char* find_nextstr (char* string);
int my_strcmp (char* str1, char* str2);
is_boundary_cond check_boundary_cond (char sym_1, char sym_2);
func_status swap (char** str1, char** str2);
char* skip_useless_sym (char* str);
char* search_alpha_or_digit (char* str);
func_status delete_empty_lines (struct func_parametrs* data);
func_status clean_mem (struct func_parametrs data);
const char* strerr(func_status status);

#endif