#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>


void character(char c);
int main(int num, char *word[]) {
    if (num!=2) {
        fprintf(stderr, "%s\n", word[0]);
        return 1;
    }
    char *input_str = word[1];
    int word_len = strlen(input_str);
    int i;
    
    if (word_len == 0) {
        printf("\n");
        return 0;
    }
    i= word_len-1;
    while(i>0) {
        pid_t process_id = fork();
        if (process_id == 0) {
            char x = input_str[i];
            character(x);
            exit(0);
        }else{
            if(process_id <0){
                printf("Error");
                exit(2);
            }else{
                waitpid(process_id, NULL, 0);
            }
        }
        i--;
    }
    printf("\n");
    return 0;
}
void character(char c) {
    printf("%c", c);
    fflush(stdout);
}
