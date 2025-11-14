#include <stdio.h>
#include <string.h>
#define Max_len 9
int hamming_dist(const char *b1,const char *b2){
    int distance=0;
    int l1=strlen(b1);
    int l2=strlen(b2);
    int i;
    if(l1!=l2){
        printf("Error:Binary strings must be of same length\n");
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
    char b1[Max_len];
    char b2[Max_len];
    printf("Enter string1:");
    scanf("%8s",b1);
    printf("Enter string2:");
    scanf("%8s",b2);
    int l1=strlen(b1);
    int l2=strlen(b2);
    if(!((l1==4 || l1==8) && l1==l2)){
        printf("Error:strings must be both 4 or both 8 bits long\n");
        return 1;
    }
    if(!isBinary(b1)||!isBinary(b2)){
        printf("Error:strings must be binary\n");
        return 1;
    }
    int dist=hamming_dist(b1,b2);
    if(dist!=-1){
        printf("Hamming distance = %d\n",dist);
    }
    return 0;
    }
