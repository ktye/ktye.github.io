
typedef unsigned int U;
#define R return 
#define N static __attribute__((noinline))
N
U coll(U a){R a&1?1+3*a:a>>1;}
N
U loop(U a){U b=0;for(;a!=1;){b++;a=coll(a);}R b;}
N
U down(U a){U b=127,c=0;for(;a>1;a--)if(loop(a)==b)c=a;R c;}
U main(U a){a=9*9*9*9*9*9;/*531441*/R down(a);}/*231*/
