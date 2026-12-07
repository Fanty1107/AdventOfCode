#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct{
    char** content;
    size_t size;
}List;

char *read_file(const char *path){
    FILE *fptr = fopen(path, "r");
    if(fseek(fptr, 0L, SEEK_END) != 0){
        fprintf(stderr, "Error in fseek\n");
        fclose(fptr);
        return NULL;
    }
    long size = ftell(fptr);
    if(size < 0 || fseek(fptr, 0, SEEK_SET) != 0){
        return NULL;
    }
    char *buffer = malloc((size_t)size);
    if(buffer == NULL){
        return NULL;
    }
    size_t count = fread(buffer, 1, (size_t)size, fptr);
    if(count != (size_t)size){
        fprintf(stderr, "Error in read file\n");
        return NULL;
    }
    return buffer;
}

char *trim_all(char *str, size_t str_size){
    char *str_trim = malloc(str_size); 
    size_t j = 0;
    for(size_t i = 0; i < str_size; ++i){
        if(str[i] == '\n'){
            continue;
        }
        str_trim[j++] = str[i];
    }
    str_trim[j] = '\0';
   return str_trim;
}
List create_list(char *content, size_t size){
    size_t count = (size + 2) / 3;
    char **list = malloc(count * sizeof(*list));
    if(list == NULL){
        fprintf(stderr, "Error in create list");
        return (List){NULL};
    }
    for(size_t i = 0; i < count; ++i){
        size_t start = i * 3;
        size_t chunk_len = size - start;
        if(chunk_len > 3)
            chunk_len = 3;
        list[i] = malloc(chunk_len + 1);
        if(list[i] == NULL){
            break;
        }
        memcpy(list[i], content + start, chunk_len);
        list[i][chunk_len] = '\0';
    }
    return (List){.content = list, .size = count};
}
long int* convert_list(List *list_str){
    long int *list = malloc(sizeof(long int) * list_str->size);
    if(list == NULL){
        fprintf(stderr, "Error in create the list int");
        return NULL;
    }
    for(size_t i = 0; i < list_str->size; ++i){
        list[i] = atol(list_str->content[i]);
    }
    for(size_t i = 0; i < list_str->size; ++i){
        free(list_str->content[i]);
    }
    return list;
}
void print_list(long int* list, size_t size){
    for(size_t i = 0; i < size; ++i){
        printf("%li\n", list[i]);
    }
}
