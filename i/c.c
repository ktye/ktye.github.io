typedef long long int I;
#define R return 
I   collatz(I x){R x&1?1+3*x:x>>1;}
int repeats(I x){int n=0;for(;x!=1;){n++;x=collatz(x);}R n;}
int countdown(int x){int n=127,j=0;for(;x>1;x--)if(repeats((I)x)==n)j=x;R j;}
int main(){int n=9*9*9*9*9*9;/*531441*/R countdown(n);}/*231*/
