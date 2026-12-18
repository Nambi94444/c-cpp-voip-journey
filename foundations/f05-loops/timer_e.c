#include <stdio.h>

int main(void){

    int time = 0;
    int wait = 500;
    int send = 0;
    while(time < 32000){
        printf("send at %d ms\n", time);
        send += 1;
        time += wait;
        if(wait * 2 < 4000){
            wait *= 2;
        }else{
            wait = 4000;
        }

    }
    printf("total sends: %d\n", send);

}