#include <string.h>
#include <stdio.h>
#include <stdlib.h>



int main(int argc, char* argv[]){
    char* input_file = argv[1];
    FILE* fp;
    fp = fopen(input_file, "r");

    if (fp == NULL){
        printf("No such file.");
        return 0;
    }

    static int count[1000] = {0};
    int id = 0;

    fscanf (fp, "%d", &id);
    while (!feof (fp)){
        fscanf (fp, "%d", &id);
        count[id-1]++;
    }
    int top[] = {1000,1000,1000};
    int top_count[] = {1000,1000,1000};
    for (int i = 0; i<1000;i++){
        
        if (count[i] == 0){
            continue;
        }
        if (count[i] < top_count[0]){
            top[2] = top[1];
            top[1] = top[0];
            top[0] = i;

            top_count[2] = top_count[1];
            top_count[1] = top_count[0];
            top_count[0] = count[i];
            //printf("Top %d with %d", i+1, count[i]);
        }
        else if (count[i] < top_count[1]){
            top[2] = top[1];
            top[1] = i;

            top_count[2] = top_count[1];
            top_count[1] = count[i];
        }
        else if (count[i] < top_count[2]){
            top[2] = i;

            top_count[2] = count[i];
        }
    }
    fclose(fp);
    printf("%d %d %d\n", top[0] + 1, top[1] + 1, top[2]+1);
    printf("%d %d %d\n", top_count[0], top_count[1], top_count[2]);
    printf("Final total: %d\n", (top[0]+1)*(top[1]+1)*(top[2]+1));
}