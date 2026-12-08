/*******************************************************************************
 * Name        : permstat.c
 * Author      : Nicholas Cali & Kyle Henderson
 * Date        : 6/9/2021
 * Description : get permission for a file.
 * Pledge      : I pledge my honor that I have abided by the Stevens Honor System.
 ******************************************************************************/
#include <errno.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

int perms[] = {S_IRUSR, S_IWUSR, S_IXUSR,
               S_IRGRP, S_IWGRP, S_IXGRP,
               S_IROTH, S_IWOTH, S_IXOTH};

void display_usage(char *progname) {
    printf("Usage: %s <filename>\n", progname);
}

/**
 * TODO
 * Returns a string (pointer to char array) containing the permissions of the
 * file referenced in statbuf.
 * Allocates enough space on the heap to hold the 10 printable characters.
 * The first char is always a - (dash), since all files must be regular files.
 * The remaining 9 characters represent the permissions of user (owner), group,
 * and others: r, w, x, or -.
 */
char* permission_string(struct stat *statbuf) {
    int permission_valid;
    char *result = (char*)malloc(sizeof(char) * 11);
    result[0] = '-';
    for (int i = 1; i < 10; i += 3){
        // result[] starts at index 1 (index 0 is the file type), but perms[]
        // starts at 0, so look up perms[i-1]. Using perms[i] shifted every
        // bit by one (e.g. the 'r' column showed the write bit).
        permission_valid = statbuf->st_mode & perms[i-1];
        if (permission_valid){
            result[i] = 'r';
        }else{
            result[i] = '-';
        }
        permission_valid = statbuf->st_mode & perms[i];
        if (permission_valid){
            result[i+1] = 'w';
        }else{
            result[i+1] = '-';
        }
        permission_valid = statbuf->st_mode & perms[i+1];
        if (permission_valid){
            result[i+2] = 'x';
        }else{
            result[i+2] = '-';
        }
    }
    result[10] = '\0';
    return result;
}


int main(int argc, char *argv[]) {
    if (argc != 2) {
        display_usage(argv[0]);
        return EXIT_FAILURE;
    }

    struct stat statbuf;
    if (stat(argv[1], &statbuf) < 0) {
        fprintf(stderr, "Error: Cannot stat '%s'. %s.\n", argv[1],
                strerror(errno));
        return EXIT_FAILURE;
    }

    /* TODO
     * If the argument supplied to this program is not a regular file,
     * print out an error message to standard error and return EXIT_FAILURE.
     * For example:
     * $ ./permstat iamdir
     * Error: 'iamdir' is not a regular file.
     */

    if (!S_ISREG(statbuf.st_mode)){
        fprintf(stderr, "Error: '%s' is not a regular file.\n", argv[1]);
        return EXIT_FAILURE;
    }


    char *perms = permission_string(&statbuf);
    printf("Permissions: %s\n", perms);
    free(perms);

    return EXIT_SUCCESS;
}
