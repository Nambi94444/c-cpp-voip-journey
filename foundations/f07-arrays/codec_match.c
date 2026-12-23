#include <stdio.h>

int main(void){
    int offered[4] = {0,8,18,101};
    int local[3] = {8, 0, 9};
    size_t length = sizeof(offered) / sizeof(offered[0]);
    for(size_t i = 0;  i < length; i++){
        for(size_t j = 0; j < sizeof(local) / sizeof(local[0]); j++){
            if(offered[i] == local[j]){
                printf("common codec: %d\n", local[j]);
            }
        }
    }
    return 0;

}