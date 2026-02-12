#ifndef VIEW
#define VIEW
#include "types.h"
#include <stdio.h>
typedef struct MP3_view
{
    FILE * fptr_view_file;
    char *name_view_file;
    int tag_data_size;
}view;
Status read_and_validate_view_args(char *argv[],view *v);
Status open_files_view(view *v);
Status view_operation(view *v);
void read_tag_name(view *v);
void read_tag_data_size(view* v);
void big_to_little_endian(int* n);
void read_tag_data(view *v);
#endif
