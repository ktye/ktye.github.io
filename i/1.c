long C(long x){long q;q=(x&1);;if(q){x=((3*x)+1);};if(!q){x=(x>>1);};return x;}
long B(long x){long n;n=0;;for(;;){;if(x==1)break;x=C(x);n=(n+1);};return n;}
long A(long x){long n,j;n=((8*(4*4))-1);;j=0;;for(;;){;if(x==1)break;if(B(x)==n){j=x;}x=(x-1);};return j;}
long main(){return A(9*(9*(9*(9*(9*9)))));}
