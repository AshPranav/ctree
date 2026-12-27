#include <stdio.h>
#include <dirent.h>
#include <string.h>
#include <stdlib.h>


typedef struct{
    char *name;
    int is_dir;
} Entry;

void print_prefix(int depth, int ancestors[]){

    for (int i=0; i<depth; i++){
        printf(ancestors[i] ? "    " : "|   ");
    }

}

void print_file(const char *name, int is_dir){
    
    if (is_dir)
        printf("\e[1;34m%s\e[0m\n", name);
    else
        printf("%s\n", name);
}

Entry *read_entries(const char *path, int *count){
    DIR *dir = opendir(path);

    if (!dir){
        perror("opendir failed");
        return NULL;
    }

    Entry *entries = NULL;
    
    struct dirent *dp;
    *count = 0;

    while ((dp = readdir(dir)) != NULL){
        const char *name = dp->d_name;

        if (strcmp(name, ".") == 0 || strcmp(name, "..") == 0 ) 
            continue;

        //Walk subpath
        size_t len = strlen(path) + strlen(name) + 2; // +2 one for / and other for \0
        char *full_path = malloc(len);

        if (!full_path)
            continue;


        snprintf(full_path, len, "%s/%s", path, name); 

        int is_dir = (dp->d_type == DT_DIR );
        
        Entry *temp = realloc(entries, (*count + 1) * sizeof(Entry));

        if (!temp) {
            free(full_path);
            break;
        }

        entries = temp;

        entries[*count].name = strdup(name);
        entries[*count].is_dir = is_dir;

        (*count)++;

        free(full_path);

    }

    closedir(dir);
    return entries;

        


}


int walk(const char *path, int depth, int ancestors[]){
    
    int count = 0;

    Entry *entries = read_entries(path, &count);

    if (!entries && count == 0)
        return 1;

    for (int i=0; i<count; i++){
        int is_last = (i == count - 1);

        print_prefix(depth, ancestors);

        printf(is_last ? "└── " : "├── ");

        print_file(entries[i].name, entries[i].is_dir);

        ancestors[depth] = is_last;

        if (entries[i].is_dir) {

            size_t len = strlen(path) +
                         strlen(entries[i].name) + 2;

            char *sub_path = malloc(len);

            if (sub_path) {
                snprintf(sub_path, len, "%s/%s",
                         path, entries[i].name);

                walk(sub_path, depth + 1, ancestors);

                free(sub_path);
            }
        }

        free(entries[i].name);

    }
    
    free(entries);
    return 0;
        
}   
    




int main(int argc, char **argv){
    // default path is current
    const char *path = "."; 

    if (argc > 1){
        path = argv[1];
    }

    //printf("%s\n", path);
    int ancestors[1024] = {0};
 
    int err = walk(path, 0, ancestors);

    return err;
}