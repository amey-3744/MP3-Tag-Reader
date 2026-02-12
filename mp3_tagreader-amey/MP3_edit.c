#include <stdio.h>
#include<stdlib.h>
#include "MP3_view.h"
#include <string.h>
#include "MP3_edit.h"
#include "common.h"

Status read_and_validate_edit_args(char *argv[], edit *e) {
   const char *allowed_flags[] = {"-t", "-a", "-m", "-y", "-c"};
   
   for (int i = 0; i < sizeof(allowed_flags) / sizeof(allowed_flags[0]); i++) {
       if (strcmp(argv[2], allowed_flags[i]) == 0) {
           if (argv[4] != NULL && (strcmp(strstr(argv[4], "."), ".mpeg") == 0 || strcmp(strstr(argv[4], "."), ".mp3") == 0)) {
               e->src_file_name = argv[4];
           } else {
               return failure;
           }
           e->replace_data_size = strlen(argv[3]) + 1; // including null character
           e->replace_tag_data = argv[3];
           tag_of_flag(argv, e);
           return success;
       }
   }
   
   return failure;
}

Status tag_of_flag(char* argv[], edit *e) {
    static const char* tag_names[] = {"TIT2", "TPE1", "TALB", "TYER", "TCON"};
    const char* flags[] = {"-t", "-m", "-a", "-y", "-c"};
    
    for (int i = 0; i < 5; i++) {
        if (strcmp(argv[2], flags[i]) == 0) {
            strcpy(e->tag_search, tag_names[i]);
            break;
        }
    }
}

void read_tag_found_size_edit(edit* e) {
    fread(&e->tag_found_size, sizeof(int), 1, e->fptr_src_file);
    big_to_little_endian(&e->tag_found_size);
}

void big_to_little_endian_edit(int* n) {
    int c = *n; // Save original value
    *n = ((c & 0xFF000000) >> 24) |  // Byte 1 to Byte 4
         ((c & 0x00FF0000) >> 8)  |  // Byte 2 to Byte 3
         ((c & 0x0000FF00) << 8)  |  // Byte 3 to Byte 2
         ((c & 0x000000FF) << 24); 
}

void little_to_big_endian_edit(int* n) {
    int c = *n; // Save original value
    *n = ((c & 0xFF000000) >> 24) |  // Byte 1 to Byte 4
         ((c & 0x00FF0000) >> 8)  |  // Byte 2 to Byte 3
         ((c & 0x0000FF00) << 8)  |  // Byte 3 to Byte 2
         ((c & 0x000000FF) << 24); 
}

void read_tag_name_edit(edit *e) {
    for (int i = 0; i < TAG_NAME_LEN; i++) {
        fscanf(e->fptr_src_file, "%c", &e->tag_found[i]);
    }
    e->tag_found[TAG_NAME_LEN] = '\0';
}

Status check_tag_present(edit *e) {
    fseek(e->fptr_src_file, 10, SEEK_SET);
    for (int i = 0; i < 5; i++) {
        read_tag_name_edit(e);
        if (strcmp(e->tag_search, e->tag_found) == 0) {
            e->edit_start_position = ftell(e->fptr_src_file); // verified
            read_tag_found_size_edit(e);
            e->src_position_to_copy = ftell(e->fptr_src_file) + FLAG_SIZE + e->tag_found_size - 1;
            printf("%d\n", e->src_position_to_copy);
            return success;
        }
        read_tag_found_size_edit(e);
        fseek(e->fptr_src_file, FLAG_SIZE + e->tag_found_size - 1, SEEK_CUR);
    }
    printf("Failed in check\n");
    return failure;
}

Status open_files_edit(edit *e) {
    e->fptr_src_file = fopen(e->src_file_name, "rb");
    if (e->fptr_src_file == NULL) {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", e->src_file_name);
        return failure;
    }
    return success;
}

Status create_dest_file(edit *e) {
    if (strcmp(strstr(e->src_file_name, "."), ".mpeg") == 0) {
        e->dest_file_name = "copy.mpeg";
        e->fptr_dest_file = fopen(e->dest_file_name, "wb");
    } else if (strcmp(strstr(e->src_file_name, "."), ".mp3") == 0) {
        e->dest_file_name = "copy.mp3";
        e->fptr_dest_file = fopen(e->dest_file_name, "wb");
    }
    if (e->fptr_src_file == NULL) {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to create file %s\n", e->dest_file_name);
        return failure;
    }
    return success;
}

Status copy_upto_tag_name(edit *e) {
    char *buffer = (char*)malloc(e->edit_start_position);
    if (!buffer) {
        printf("Failed to allocate buffer\n");
        return failure;
    }
    fseek(e->fptr_src_file, 0, SEEK_SET);
    fseek(e->fptr_dest_file, 0, SEEK_SET);
    fread(buffer, 1, e->edit_start_position, e->fptr_src_file);
    fwrite(buffer, 1, e->edit_start_position, e->fptr_dest_file);
    free(buffer);
    return success;
}

void copy_new_tag_data_size(edit* e) {
    int replace_data_size_big_endian = e->replace_data_size;
    little_to_big_endian_edit(&replace_data_size_big_endian);
    fwrite(&replace_data_size_big_endian, sizeof(int), 1, e->fptr_dest_file);
}

void copy_new_tag_data(edit *e) {
    // Move the file pointer forward by FLAG_SIZE bytes
    fseek(e->fptr_dest_file, FLAG_SIZE, SEEK_CUR);
    // Write the tag data, including the null character
    fwrite(e->replace_tag_data, 1, e->replace_data_size - 1, e->fptr_dest_file);
}

void copy_remaining_data(edit *e) {
    fseek(e->fptr_src_file, e->src_position_to_copy, SEEK_SET);
    printf("%ld\n", ftell(e->fptr_src_file));
    int byte;
    while ((byte = fgetc(e->fptr_src_file)) != EOF) {
        fputc(byte, e->fptr_dest_file);
    }
}

void rename_file_name(edit *e) {
    rename(e->dest_file_name, e->src_file_name);
}

Status edit_operation(edit *e) {
   if (open_files_edit(e) == success) {
        printf("INFO : Successfully opened file to be edited\n");
        if (check_tag_present(e) == success) {
            if (create_dest_file(e) == success) {
                copy_upto_tag_name(e);
                copy_new_tag_data_size(e);
                copy_new_tag_data(e);
                copy_remaining_data(e);
                rename_file_name(e);
            } else {
                return failure;
            }
        } else {
            printf("Tag is not present in file\n");
            return failure;
        }
   } else {
        printf("INFO : Failed in Opening file to be edited\n");
        return failure;
   }
   return success;
}
