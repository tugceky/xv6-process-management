#include <string.h>
#include <pthread.h>
#include <stdlib.h>
#include <stdio.h>

struct char_data {
    char ch;
};

void* character(void* ptr);

int main(int number, char *words[]) {
    
    if (number != 2) {
        fprintf(stderr, "Error: Please must enter a string\n");
        return 1;
    }
    char *input_str = words[1];
    int dimension = strlen(input_str);
    if (dimension == 0) {
        printf("\n");
        return 0;
    }
    pthread_t *pt_id = (pthread_t *)malloc(dimension * sizeof(pthread_t));
    struct char_data **data = (struct char_data **)malloc(dimension * sizeof(struct char_data *));
    
    if (pt_id== NULL || data== NULL) {
        fprintf(stderr,"Error:Memory could not be allocated.\n");
        return 3;
    }
        int i = 0;
        int error_num = 0;
        int situation;

        while (i < dimension && error_num == 0) {
            data[i] = (struct char_data *)malloc(sizeof(struct char_data));
            if (data[i] == NULL) {
                fprintf(stderr,"Error:Out of memory. %d\n", i);
                error_num = 3;
                break;
            }
            data[i]->ch = input_str[dimension - 1 - i];
            situation = pthread_create(&pt_id[i], NULL, character, data[i]);
            
            if (situation!= 0) {
                fprintf(stderr,"Error:Thread could not be created %d\n", i);
                error_num = 2;
                free(data[i]);
                break;
            }
            i++;
        }
        int j = 0;
        while (j < i) {
            pthread_join(pt_id[j], NULL);
            free(data[j]);
            j++;
        }
        free(pt_id);
        free(data);
        printf("\n");
}
void* character(void* ptr) {
    struct char_data* data_char = (struct char_data*)ptr;
    printf("%c", data_char->ch);
    return NULL;
}
