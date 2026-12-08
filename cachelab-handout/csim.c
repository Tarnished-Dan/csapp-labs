#include "cachelab.h"
#include <stdlib.h>   // atoi、exit
#include <unistd.h>   // getopt、optarg
#include <stdio.h>
#include <getopt.h>
/* Usage: ./csim-ref [-hv] -s <s> -E <E> -b <b> -t <tracefile> */ /*s number of index bits , E-line , b-num of block bits */
/* I:instruction load*/
/* M:data modify */
/* L:data load*/
/* S:data store*/
/* operation address, size */

/* */
int main(int argc , char *argv[])
{  
    int s = -1; int E = -1 ; int b = -1;
    char *file = NULL;
    int opt;
    while((opt = getopt(argc , argv , "s:E:b:t:")) != -1){
        switch(opt){
            case 's':
                s = atoi(optarg);
                break;
            case 'E':
                E = atoi(optarg);
                break;
            case 'b':
                b = atoi(optarg);
                break;
            case 't':
                file = optarg;
                break;
            default:   // 遇到不认识的选项，或者该带参数的选项没带参数
                fprintf(stderr, "Usage: %s -n <num> -f <file> [-v]\n", argv[0]);
                exit(1);
        }
    }
    if( s <=0 || E <=0 || b<=0 || file == NULL){
    printf("Invali Value");
    return 0;
    }

    FILE *fp = fopen(file, "r" );
    if (fp == NULL) {
        perror("打开文件失败");
        return 1;
    }

    char operation; unsigned long address ;int size;
    while( fscanf(fp , " %c %lx,%d" , &operation , &address , &size)== 3 ){
        if (operation == 'I'){
            continue;}
        printf("%c ,%lx,%d\n", operation , address , size);
    }


    printSummary(0, 0, 0);
    printf("s = %d , E = %d , b = %d\n" , s,E,b);

    return 0;
}
