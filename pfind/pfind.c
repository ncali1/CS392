/*******************************************************************************
* Name        : pfind.c
* Author      : Nicholas Cali & Kyle Henderson
* Date        : 6/10/2021
* Description : finds and prints out files whos permissions match a given string.
* Pledge      : I pledge my honor that I have abided by the Stevens Honor System.
******************************************************************************/
#include <errno.h>
#include <getopt.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <stdbool.h>
#include <dirent.h>
#include <string.h>
#include <limits.h>

#define BUFSIZE 128

int perms[] = {S_IRUSR, S_IWUSR, S_IXUSR,
               S_IRGRP, S_IWGRP, S_IXGRP,
               S_IROTH, S_IWOTH, S_IXOTH};


void usage(){
    printf("Usage: ./pfind -d <directory> -p <permissions string> [-h]\n");
}


char* permission_string(struct stat *statbuf) {
    int permission_valid;
    char *result = (char*)malloc(sizeof(char) * 10);
    for (int i = 0; i < 8; i += 3){
        permission_valid = statbuf->st_mode & perms[i];
        if (permission_valid){
            result[i] = 'r';
        }else{
            result[i] = '-';
        }
        permission_valid = statbuf->st_mode & perms[i+1];
        if (permission_valid){
            result[i+1] = 'w';
        }else{
            result[i+1] = '-';
        }
        permission_valid = statbuf->st_mode & perms[i+2];
        if (permission_valid){
            result[i+2] = 'x';
        }else{
            result[i+2] = '-';
        }
    }
    result[9] = '\0'; // malloc'd 10 bytes but never terminated the string
    return result;
}


bool baddir(char* parmesan){
    for (int x=0;x<=8;x++){
        if(parmesan[x]!='-'){
            return false;
        }
    }
    return true;
}

bool matcher(char* parmesan, char* other){
    for (int x=0; x<=8;x++){
        if(parmesan[x]!=other[x]){
            return false;
        }
    }
    return true;
}

bool valid(char* parmesan){
    if(strlen(parmesan)!=9){
        return false;
    }
    else{
        for (int x=0;x<8;x+=3){
            if(parmesan[x]!='r'&&parmesan[x]!='-'){
                return false;
            }
            if(parmesan[x+1]!='w'&&parmesan[x+1]!='-'){
                return false;
            }
            if(parmesan[x+2]!='x'&&parmesan[x+2]!='-'){
                return false;
            }
        }
        return true;
    }
}

// Recursively prints every file under 'files' whose permissions match 'parmesan'.
// Returns EXIT_SUCCESS, or EXIT_FAILURE if the starting directory is unusable.
int runner(char* files, char* parmesan, int path){
    char buf[PATH_MAX];
    DIR *dir;
    if(realpath(files,buf)==NULL){
        fprintf(stderr, "Error: Cannot stat '%s'. %s.\n", files, strerror(errno));
        return EXIT_FAILURE;
    }
    if((dir=opendir(buf))==NULL){
        fprintf(stderr, "Error: Cannot open directory '%s'. %s.\n", buf, strerror(errno));
        return EXIT_FAILURE;
    }
    struct stat starter;
    char name[PATH_MAX+2];
    struct dirent *begin;
    name[0] = '\0';

    if(strcmp(buf,"/")){
        strncpy(name,buf,PATH_MAX);
        name[PATH_MAX] = '\0';
    }
    size_t length=strlen(name)+1;
    name[length-1]='/';
    name[length]='\0';

    while ((begin = readdir(dir)) != NULL){
        if (strcmp(begin->d_name, ".") == 0 || strcmp(begin->d_name, "..") == 0){
            continue;
        }
        strncpy(name+length,begin->d_name,PATH_MAX-length);
        name[PATH_MAX] = '\0';
        // Stat the full path. (The old code stat'ed just the file name, which
        // is relative to the current directory, not the one being searched.)
        // lstat, so symbolic links are reported rather than followed.
        if(lstat(name, &starter) < 0){
            fprintf(stderr, "Error: Cannot stat file '%s'. %s.\n", name, strerror(errno));
            continue;
        }

        char *perm = permission_string(&starter);
        if (matcher(perm, parmesan)){
            printf("%s\n", name);
        }
        free(perm);

        // S_ISDIR works on every file system; d_type can be DT_UNKNOWN
        if (S_ISDIR(starter.st_mode)){
            DIR *sub = opendir(name);
            if (sub == NULL){
                // Report the real reason (e.g. permission denied) instead of
                // guessing from the permission bits
                fprintf(stderr, "Error: Cannot open directory '%s'. %s.\n", name, strerror(errno));
            }else{
                closedir(sub);
                runner(name, parmesan, path);
            }
        }
    }
    closedir(dir);
    return EXIT_SUCCESS;
}

int main(int argc, char *argv[]) {
    bool display=false, dir=false, perm=false;
    char *directory = NULL, *right = NULL;
    if(argc==1){
        usage();
        return EXIT_FAILURE;
    }
    // getopt fills in optarg for options that take a value, so there is no
    // need to work out argument positions by hand (which broke when the
    // options came in a different order)
    int c;
    opterr = 0;
    while((c = getopt(argc, argv, ":hd:p:")) != -1){
        switch(c){
        case 'h':
            display=true;
            break;
        case 'd':
            dir=true;
            directory = optarg;
            break;
        case 'p':
            perm=true;
            right = optarg;
            break;
        case ':':
            fprintf(stderr, "Error: Option '-%c' requires an argument.\n", optopt);
            return EXIT_FAILURE;
        case '?':
            fprintf(stderr, "Error: Unknown option '-%c' received.\n", optopt);
            return EXIT_FAILURE;
        }
    }

    if (display){
        usage();
        return EXIT_SUCCESS;
    }
    if(!dir && !perm){
        usage();
        return EXIT_FAILURE;
    }else if(!dir){
        fprintf(stderr, "Error: Required argument -d <directory> not found.\n");
        return EXIT_FAILURE;
    }else if(!perm){
        fprintf(stderr, "Error: Required argument -p <permissions string> not found.\n");
        return EXIT_FAILURE;
    }
    if(!valid(right)){
        fprintf(stderr, "Error: Permissions string '%s' is invalid.\n", right);
        return EXIT_FAILURE;
    }
    return runner(directory, right, 0);
}
