/**********************************
 * Name:  sk soniya
 * Description: MP3 Tag Reader
 * Date: 25/12/2024
**********************************/


#include <stdio.h>
#include "types.h"
#include "common.h"
#include <string.h>
#include "MP3_view.h"
#include "MP3_edit.h"

void print_usage(void);

int main(int argc, char **argv) {
    view v;
    edit e;

    // Check the operation type (view or edit)
    OperationType operationType = check_operation_type(argv);

    if (operationType == e_view) {
        // Handle view operation
        if (argc == 3 && read_and_validate_view_args(argv, &v) == success) {
            printf("Argument validation for viewing was successful.\n");
            if (view_operation(&v) == success) {
                printf("The view operation completed successfully!\n");
                printf("Operation Finished --> View Completed\n");
            } else {
                printf("Failed to execute the view operation.\n");
            }
        } else {
            printf("Invalid or incomplete arguments for viewing.\n");
            printf("Please ensure the arguments are correctly passed.\n");
        }
    } else if (operationType == e_edit) {
        // Handle edit operation
        if ((argc == 5 || argc == 4) && read_and_validate_edit_args(argv, &e) == success) {
            printf("Argument validation for editing completed successfully.\n");
            if (edit_operation(&e) == success) {
                printf("Editing was successful!\n");
                printf("Operation Finished --> Edit Completed\n");
            } else {
                printf("The edit operation could not be completed.\n");
            }
        } else {
            printf("Failed to validate arguments for editing.\n");
            printf("Ensure the replacement data and flags are correct.\n");
        }
    } else {
        // Handle invalid operation type
        print_usage();
    }
}

// Function to print usage information
void print_usage() {
    printf("------------- ERROR -------------\n");
    printf("Invalid command-line arguments.\n");
    printf("Correct usage:\n");
    printf("For viewing: ./a.out -v <mp3/mpeg_file>\n");
    printf("For editing: ./a.out -e -t/-a/-A/-m/-y/-c <replacement_data> <mp3/mpeg_file>\n");
    printf("For help: ./a.out --help\n");
    printf("------------- ERROR -------------\n");
}

// Function to check the operation type based on the command line argument
OperationType check_operation_type(char *argv[]) {
    if (argv[1] != NULL) {
        if (strcmp(argv[1], "-v") == 0) {
            return e_view;
        } else if (strcmp(argv[1], "-e") == 0) {
            return e_edit;
        }
    }
    return unsupported;  // If no valid operation type is found
}
