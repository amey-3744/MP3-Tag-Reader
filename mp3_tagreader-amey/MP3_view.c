#include <stdio.h>
#include "MP3_view.h"
#include <string.h>
#include "common.h"

Status open_files_view(view *v) {
    v->fptr_view_file = fopen(v->name_view_file, "rb");
    if (v->fptr_view_file == NULL) {
        perror("fopen");
        fprintf(stderr, "ERROR: Failed to open the file '%s'. Please check if the file exists and is accessible.\n", v->name_view_file);
        return failure;
    }
    return success;
}

Status read_and_validate_view_args(char *argv[], view* v) {
    if (argv[2] != NULL && (strcmp(strstr(argv[2], "."), ".mpeg") == 0 || strcmp(strstr(argv[2], "."), ".mp3") == 0)) {  
        v->name_view_file = argv[2];
        return success;
    }
    printf("Invalid file extension. Please provide a valid MP3 or MPEG file.\n");
    return failure;
}

void read_tag_name(view *v) {
    char tag_name[TAG_NAME_LEN];
    for (int i = 0; i < TAG_NAME_LEN; i++) {
        fscanf(v->fptr_view_file, "%c", &tag_name[i]);
    }
    tag_name[TAG_NAME_LEN] = '\0';  // Ensure null-terminated string
    printf("Tag Name: %s\n", tag_name);
}

void read_tag_data_size(view* v) {
    fread(&v->tag_data_size, sizeof(int), 1, v->fptr_view_file);
    big_to_little_endian(&v->tag_data_size);
    // printf("%d\n", v->tag_data_size);  // If you want to debug tag size, uncomment this line
    printf("Tag Data Size: %d bytes\n", v->tag_data_size);
}

void big_to_little_endian(int* n) {
    int c = *n;  // Save original value
    *n = ((c & 0xFF000000) >> 24) |  // Byte 1 to Byte 4
         ((c & 0x00FF0000) >> 8)  |  // Byte 2 to Byte 3
         ((c & 0x0000FF00) << 8)  |  // Byte 3 to Byte 2
         ((c & 0x000000FF) << 24); 
}

void read_tag_data(view *v) {
    fseek(v->fptr_view_file, FLAG_SIZE, SEEK_CUR);
    char tag_data[v->tag_data_size];
    for (int i = 0; i < v->tag_data_size - 1; i++) {
        fscanf(v->fptr_view_file, "%c", &tag_data[i]);
    }
    tag_data[v->tag_data_size - 1] = '\0';  // Null-terminate the string
    printf("Tag Data: %s\n", tag_data);
}

Status view_operation(view *v) {
    if (open_files_view(v) == success) {
        printf("INFO: The file '%s' was opened successfully for viewing.\n", v->name_view_file);
        fseek(v->fptr_view_file, 10, SEEK_SET);

        for (int i = 0; i < 5; i++) {
            read_tag_name(v);
            read_tag_data_size(v);
            read_tag_data(v);
        }
    } else {
        printf("ERROR: Failed to open the file '%s' for viewing.\n", v->name_view_file);
        return failure;
    }
    return success;
}
