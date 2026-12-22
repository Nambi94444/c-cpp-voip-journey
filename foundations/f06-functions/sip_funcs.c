#include <stdio.h>
#include <stdint.h>

int bandwidth_bps(int bitrate, int ptime);

int response_class(int response){
    int result;

    if(response >= 100 && response <= 199){
        result = 1;
    }else if(response >= 200 && response <= 299){
        result = 2;
    }else if(response >= 300 && response <= 399){
        result = 3;
    }else if(response >= 400 && response <= 499){
        result = 4;
    }else if(response >= 500 && response <= 599){
        result = 5;
    }else if(response >= 600 && response <= 699){
        result = 6;
    }else{
        result = 0;
    }
    
    return result;
}

int is_final_response(int response){
    int result;

    if(response >= 200 && response <= 699){
        result = 1;
    }else{
        result = 0;
    }

    return result;
}



int main(void){
    printf(" %d -> %d\n", 100, response_class(100));
    printf(" %d -> %d\n", 199, response_class(199));
    printf(" %d -> %d\n", 200, response_class(200));
    printf(" %d -> %d\n", 486, response_class(486));
    printf(" %d -> %d\n", 699, response_class(699));
    printf(" %d -> %d\n", 99, response_class(99));
    printf(" %d -> %d\n", 700, response_class(700));   
    
    printf(" %d -> final? %d\n", 100, is_final_response(100));
    printf(" %d -> final? %d\n", 199, is_final_response(199));
    printf(" %d -> final? %d\n", 200, is_final_response(200));
    printf(" %d -> final? %d\n", 486, is_final_response(486));
    printf(" %d -> final? %d\n", 699, is_final_response(699));
    printf(" %d -> final? %d\n", 99, is_final_response(99));
    printf(" %d -> final? %d\n", 700, is_final_response(700));
    printf("bandwidth_bps %d\n", bandwidth_bps(8000, 20));
    printf("bandwidth_bps %d\n", bandwidth_bps(64000, 20));
    printf("bandwidth_bps %d\n", bandwidth_bps(8000, 30));
    printf("bandwidth_bps %d\n", bandwidth_bps(8000, 0));
    printf("bandwidth_bps %d\n", bandwidth_bps(-5, 20));
    return 0;
}
int bandwidth_bps(int bitrate, int ptime){

    if(ptime <= 0 || bitrate <= 0){
        return 0;
    }
    uint8_t ip = 20 * 8;
    uint8_t udp = 8 * 8;
    uint8_t rtp = 12 * 8;
    uint16_t  bits = ip + udp + rtp;
    return bits * 1000/ptime + bitrate;
}