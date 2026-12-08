/*******************************************************************************
* Name        : spfind.c
* Author      : Nicholas Cali & Kyle Henderson
* Date        : 6/14/2021
* Description : returns permission output sorted
* Pledge      : I pledge my honor that I have abided by the Stevens Honor System.
******************************************************************************/
#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <wait.h>


bool starts_with(const char *str, const char *prefix) {
    if(strlen(prefix) > strlen(str)){
      return false;
    }else{
      return (strncmp(prefix, str, strlen(prefix)) == 0);
    } 

}


int main(int argc, char *argv[]){
    if (argc == 1){
        printf("Usage: ./spfind -d <directory> -p <permissions string> [-h]\n");
        return EXIT_SUCCESS;
    }
    int pf_to_s[2], s_to_p[2];
    pid_t ids[2];
    int stat;
    if (pipe(pf_to_s) == -1 || pipe(s_to_p) == -1) {
        fprintf(stderr, "Error: pipe failed. %s.\n", strerror(errno));
        return EXIT_FAILURE;
    }

    if ((ids[0] = fork()) == 0){
        close(pf_to_s[0]);
        dup2(pf_to_s[1], STDOUT_FILENO);
        close(s_to_p[1]);
        close(s_to_p[0]);
        if(execv("./pfind", argv) == -1){
            fprintf(stderr, "Error: pfind failed.\n");
            exit(EXIT_FAILURE);
        }
    }else if(ids[0] < 0){
       	fprintf(stderr, "Error: fork failed. %s.\n", strerror(errno));
        return EXIT_FAILURE;
    }

    if ((ids[1] = fork()) == 0){
        close(pf_to_s[1]);
        dup2(pf_to_s[0], STDIN_FILENO);
        close(pf_to_s[0]);
        close(s_to_p[0]);
        dup2(s_to_p[1], STDOUT_FILENO);
        if(execlp("sort", "sort", NULL) == -1){
            fprintf(stderr, "Error: sort failed.\n");
            exit(EXIT_FAILURE);
        }    
    }else if(ids[1] < 0){
       	fprintf(stderr, "Error: fork failed. %s.\n", strerror(errno));
        return EXIT_FAILURE;
    }


    close(s_to_p[1]);
    dup2(s_to_p[0], STDIN_FILENO);
    close(s_to_p[0]);
    close(pf_to_s[1]);
    close(pf_to_s[0]);

    // Read sort's output BEFORE waiting on the children. Waiting first can
    // deadlock: once the output is bigger than the pipe buffer (64 KB on
    // Linux), sort blocks on write and never exits.
    int match_count = 0;
    bool usage_printed = false;
    bool first_chunk = true;
    char buf[4096];
    while (1) {
        ssize_t count = read(STDIN_FILENO, buf, sizeof(buf));
        if (count == -1) {
            if (errno == EINTR) {
                continue;
            }
            perror("read()");
            exit(EXIT_FAILURE);
        } else if (count == 0) {
            break;
        }
        if (first_chunk && count >= 5 && strncmp(buf, "Usage", 5) == 0) {
            usage_printed = true;
        }
        first_chunk = false;
        // Only look at the bytes actually read (the old loop scanned the
        // whole buffer, counting stale newlines, then subtracted 2 to compensate)
        for (ssize_t i = 0; i < count; i++) {
            if (buf[i] == '\n') {
                match_count++;
            }
        }
        if (write(STDOUT_FILENO, buf, count) == -1) {
            perror("write()");
            exit(EXIT_FAILURE);
        }
    }

    int exit_code = EXIT_SUCCESS;
    for (int i = 0; i < 2; i++){
        if (waitpid(ids[i], &stat, 0) == -1) {
            perror("waitpid()");
            exit(EXIT_FAILURE);
        }
        if (!WIFEXITED(stat) || WEXITSTATUS(stat) != EXIT_SUCCESS) {
            exit_code = EXIT_FAILURE;
        }
    }

    if (!usage_printed && exit_code == EXIT_SUCCESS) {
        printf("Total matches: %d\n", match_count);
    }
    return exit_code;
}
