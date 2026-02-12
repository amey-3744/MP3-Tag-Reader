#ifndef EDIT
#define EDIT
#include "types.h"
#include "common.h"
typedef struct MP3_edit
{ 
    FILE *fptr_src_file;
    char *src_file_name;
    unsigned int replace_data_size;
     
    char *replace_tag_data;
    int edit_start_position;
    int src_position_to_copy;
    unsigned int tag_found_size;
    char tag_search[TAG_NAME_LEN+1];
    char tag_found[TAG_NAME_LEN+1];

    FILE *fptr_dest_file;
    char* dest_file_name;
}edit;
//read and validate arguments for editing
Status read_and_validate_edit_args(char *argv[],edit *e);

//function to perform editing
Status edit_operation(edit *e);

//open required file for editing
Status open_files_edit(edit *e);

//identify which tag to be edited
Status tag_of_flag(char* argv[],edit *e);

//read each tag name from main file to compare with the tag name to be edited
void read_tag_found_name(edit* e);

//check whether tag mentioned to edit is present in the main file or not
Status check_tag_present(edit *e);

//create an empty file with same extension as main file
Status create_dest_file(edit *e);

//copy main file contents upto the tag name of the tag data mentioned to edit
Status copy_upto_tag_name(edit *e);


//copy new tag data size to the new file
void copy_new_tag_data_size(edit* e);

//copy new tag data to the new file
void copy_new_tag_data(edit *e);

//copy remaining content of main file to new
void copy_remaining_data(edit *e);

//read the old tag data size of the tag needed to be edited in the main file
void read_tag_found_size(edit* e);
void big_to_little_endian_edit(int* n);
void little_to_big_endian_edit(int* n);
void rename_file_name(edit *e);
#endif