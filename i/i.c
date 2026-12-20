//(1)switch-based interpreter
#include<stdio.h>
#include<stdint.h>
typedef int64_t I;
#define eval(x)   intr(x,0,0)
#define call(x,y) intr(x,1,y)
I s[99],sp=0;I pop(void){return s[--sp];}void push(I x){s[sp++]=x;}
int clos(char*x,int i,char*s){int y=1,c;while(c=x[++i],y)c==s[0]?++y:c==s[1]?--y:0;return i-1;}
I intr(char*x,int f,I y){I v[26],i=-1,c,l;I a,b;if(f)v[23]=y; 
 for(;;){c=x[++i]; switch(c){
  case'a'...'z':push(a);a=v[c-'a'];break;
  case'A'...'Z':v[c-'A']=a;a=pop();break;
  case'0'...'9':push(a);a=c-'0';break;
  case'+':a=pop()+a;break;
  case'-':a=pop()-a;break;
  case'*':a=pop()*a;break;
  case'/':a=pop()>>a;break;
  case'&':a=pop()&a;break;
  case'<':a=pop()<a;break;
  case'=':a=pop()==a;break;
  case'>':a=pop()>a;break;
  case'!':a=!a;break;
  case'(':b=clos(x,i,"()");if(!a)i=b;a=pop();break;    //if
  case')':break;
  case'{':b=i;i=clos(x,b,"{}");a=call(x+b+1,a);break;  //lambda
  case'[':l=i;break;                                   //loop
  case']':i=l;break;
  case'?':if(a)i=clos(x,i,"[]");a=pop();break;         //breakif
  default: pop();if(a<0)printf("neg\n");return a;
 }}}
int main(int n,char**a){return eval(a[1]);}
