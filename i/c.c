typedef unsigned int U;
#define R return 
U coll(U a){R a&1?1+3*a:a>>1;}
U loop(U a){U b=0;for(;a!=1;){b++;a=coll(a);}R b;}
U down(U a){U b=127,c=0;for(;a>1;a--)if(loop(a)==b)c=a;R c;}
U main(U a){a=9*9*9*9*9*9;/*531441*/R down(a);}/*231*/
