#include "utils.c"

int main(){
    char *content = read_file("list.txt");
    char *trim_cont;
    if(content != NULL){
        size_t size = strlen(content);
        //remove all spaces
        trim_cont = trim_all(content, size);
        //create the str list
        List list_str= create_list(content, size);
        //get numbers from str nums list List char **content is free un convert_list
        //TODO: fix the buggy convert_list some numbers is only two digits or 0
        long int *list_int = convert_list(&list_str);
        printf("%lu", list_int[703]);
        //print_list(list_int, list_str.size);
    }
    free(trim_cont);
    free(content);
    return 0;
}
