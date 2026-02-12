#ifndef TYPES_H
#define TYPES_H
//#pragma message("TYPES_H included")
/* User defined types */
typedef unsigned int uint;

/* Status will be used in fn. return type */
typedef enum
{
    success,
    failure
} Status;

typedef enum
{
    e_view,
    e_edit,
    unsupported
} OperationType;

#endif