#include <stdio.h>

int main(void){

    int replay;
    int flag = 0;
    if(scanf("%d", &replay) != 1){
        printf("invalid input\n");
        return 1;
    }
    int time = 0;
    int wait = 500;
    int send = 0;
    while(time < 32000){

        printf("send at %d ms\n", time);
        send += 1;
        if(replay == send){
            printf("200 OK received, stop\n");
            flag = 1;
            break;
        }
        time += wait;
        if(wait * 2 < 4000){
            wait *= 2;
        }else{
            wait = 4000;
        }

    }
    if(flag == 0){
        printf("408 Request Timeout");
    }


}