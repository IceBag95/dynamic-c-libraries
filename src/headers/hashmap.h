#ifndef HASHMAP
#define HASHMAP

#include "linked-list.h"

DEFINE_LIST_ESSENTIALS(int);

typedef struct ret {
    int   status;
    char *err_msg;
} Ret_result;

typedef struct hashmap_int {
    int        key_size;
    char       **keys;
    List(int)* ;
} Hashmap_Int;


#endif
