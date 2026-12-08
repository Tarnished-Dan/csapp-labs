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
typedef struct{
    long unsigned tag;
    long unsigned set_index;
    long unsigned block_offset; 
}ParsedAddr;

ParsedAddr handle_address(long unsigned address , int s , int b){
    ParsedAddr res;
    res.tag = address >> (s + b);
    res.set_index = (address >> b ) & ((1UL << s) - 1);
    res.block_offset = address & ((1UL << b) - 1);     
    return res;
}

typedef struct{
    int valid_bit;
    long unsigned tag;
    long unsigned block;
    int LRU_counter;
}CacheLine;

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
    int hit = 0 , miss = 0 , eviction = 0;
    long unsigned S = 1UL << s;
    /*malloc memory*/
    //S 为行数，一行一个Set，分配指向每一行的指针数组(所以sizeof的是CacheLine的指针)
    CacheLine **cache = malloc(S * sizeof(CacheLine *));
    if (cache == NULL){
        exit(1);
    }
    //E 为列数，也是列索引，每个索引对应一个CacheLine
    for (int i = 0 ; i < S ; i++){
        cache[i] = calloc(E , sizeof(CacheLine));
        if (cache[i] == NULL){
            exit(1);
        }
    }

    while( fscanf(fp , " %c %lx,%d" , &operation , &address , &size)== 3 ){
        if (operation == 'I'){
            continue;}
        printf("%c ,%lx,%d\n", operation , address , size);
        /*创建处理wordaddress*/
        ParsedAddr tmp; 
        tmp= handle_address(address , s , b);
        printf("tag = %lx ,set_index = %lx ,offset = %lx\n",tmp.tag , tmp.set_index ,tmp.block_offset);



    }
    fclose(fp);




    printSummary(hit, miss, eviction);
    printf("s = %d , E = %d , b = %d\n" , s,E,b);


    //main函数最后，free掉malloc的memory,先内后外
    for(int i = 0; i < S ; i++){
        free(cache[i]);
    }
    free(cache);
    return 0;
}
