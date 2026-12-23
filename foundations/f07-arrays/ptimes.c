#include <stdio.h>

int main(void){
    int ptime[3] = {10, 20, 30};
    ptime[1] = 40;
    for(int i =0;i<3; i++){
        printf("ptime[%d] = %d\n", i, ptime[i]);
    }
}