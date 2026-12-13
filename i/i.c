
//source lang:
//1char per token, no whitespace, x(get var) X(set var), literals single digit ints: 0123456789
//arithmetic: +-*/ compare: <=>  monadic: !not ~neg
//lambda: {...} x(arg) others locals
//loop:   [...] :(break)
//if:     (...) 
//ifelse: cXx(.then.)x!(.else.)
//call:   .  e.g. []3.  or f3.
//
//e.g. sum til x:   {0A1I[xi>:ai+A1i+I]}S
#include<stdio.h>

#define eval(x)   intr(x,0,0)
#define call(x,y) intr(x,1,y)

int s[99],sp=0;int pop(void){return s[--sp];}void push(int x){s[sp++]=x;}
int clos(char*x,int i,int a,int b){int y=1,c;while(c=x[++i],y)c==a?++y:c==b?--y:0;return i;}
int intr(char*x,int f,int y){int v[26],i=-1,c,a,b,l;if(f)v[23]=y;  printf("intr %s (f=%d) y=%d\n",x,f,y);
 for(;;){c=x[++i];printf("i=%d c=%c\n",i,c); switch(c){
  case'a'...'z':push(a);a=v[c-'a'];break;
  case'A'...'Z':v[c-'A']=a;a=pop();break;
  case'0'...'9':push(a);a=c-'0';break;
  case'+':a=a+pop();break;
  case'-':a=a-pop();break;
  case'*':a=a*pop();break;
  case'/':a=a/pop();break;
  case'<':a=a<pop();break;
  case'=':a=a==pop();break;
  case'>':a=a>pop();break;
  case'!':a=!a;break;
  case'~':a=-a;break;
  case'(':b=clos(x,i,'(',')');if(a)a=eval(x+i+1);i=b;break; //if
  case'{':push(a);a=1+i;i=clos(x,i,'{','}');printf("lambda %d\n",a);break;          //lambda
  case'.':b=pop();a=call(x+b,a);break;                      //call
  case'[':l=i;break;                                        //loop
  case']':i=l;break;
  case':':i=clos(x,i,'[',']');break;                        //break
  default: return a;
 }}}
int main(int n,char**a){return eval(n>1?a[1]:"{0A1I[xi>(:)ai+A1i+I]}9.");}
