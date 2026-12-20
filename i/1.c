#include<stdio.h>
#include<stdlib.h>
#include<stdint.h>

typedef int64_t I;

I C(I x){/*printf("x=%ld\n",x);*/long q;q=(x&1);;if(q){x=((3*x)+1);};if(!q){x=(x>>1);};if(x<0)printf("x neg\n");/*push(x);*/return x;}
int B(I x){/*printf("x=%ld\n",x);*/long n;n=0;;for(;;){;if(x==1)break;x=C(x);n=(n+1);};return n;}
int A(int x){/*printf("x=%ld\n",x);*/long n,j;n=((8*(4*4))-1);;j=0;;for(;;){;if(x==1)break;if(B((I)x)==n){j=x;}x=(x-1);};return j;}
int main(){return A(9*(9*(9*(9*(9*9)))));}
