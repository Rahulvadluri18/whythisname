#include <stdio.h>
#include <string.h>
#define CODEWORDS 8
#define Max_len 9
int hamming_dist(const char *b1,const char *b2){
    int distance=0;
    int l1=strlen(b1);
    int l2=strlen(b2);
    int i;
    if(l1!=l2){
        printf("Error:Binary strings must be of same length");
        return -1;
    }
    for(i=0;i<l1;i++){
        if(b1[i]!=b2[i]){
            distance++;
        }
    }
    return distance;
}
int isBinary(const char *bin){
    int i;
    for(i=0;bin[i]!='\0';i++){
        if(bin[i]!='0'&&bin[i]!='1'){
            return 0;
        }
    }
    return 1;
}
int main(){
    char codewords[CODEWORDS][Max_len];
    int length=0;
    int i,j;
    printf("Enter %d code words (each 4 or 8 bits):\n",CODEWORDS);
    for(i=0;i<CODEWORDS;i++){
        printf("Code word %d:",i+1);
        scanf("%8s",codewords[i]);
        int l1=strlen(codewords[i]);
        if(i==0){
            if(l1!=4&&l1!=8){
                printf("Error:code word length must be 4 or 8 bits\n");
                return 1;
            }
            length=l1;
            }
            else{
                if(l1!=length){
                    printf("Error:All code words must be the same length\n");
                    return 1;
                }
            }
            if(!isBinary(codewords[i])){
                printf("Error:code word must contain only 0s and 1s");
                return 1;
            }
    }
    int min_dist=length+1;
    for(i=0;i<CODEWORDS-1;i++){
        for(j=i+1;j<CODEWORDS;j++){
            int dist=hamming_dist(codewords[i],codewords[j]);
            if(dist<min_dist){
                min_dist=dist;
            }
        }
    }
    printf("Minimum hamming distance among code words:%d\n",min_dist);
    return 0;
}
