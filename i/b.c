//switch-based interpreter with precomputed jump offsets
#include<stdio.h>
typedef unsigned int U;
U s[99],sp=0;U pop(void){return s[--sp];}void push(U x){s[sp++]=x;}
U eval(char*x,U y){U v[3],i=-1,c,l;U a=0,b;v[0]=y; 
 for(;;){c=x[++i]; switch(c){
  case'a'...'c':push(a);a=v[c-'a'];break;
  case'A'...'C':v[c-'A']=a;a=pop();break;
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
  case'(':i+=a?1:x[1+i];a=pop();break;                 //if
  case')':break;
  case'{':b=i;i+=x[1+i];a=eval(x+b+2,a);break;         //lambda
  case'[':l=i;break;                                   //loop
  case']':i=l;break;
  case'?':i+=a?x[1+i]:1;a=pop();break;                 //breakif
  default: pop();return a; }}}
char next(char*x,char*y){int l=1,i=0;for(;;){char c=x[++i];if(c==y[0])l++;if(c==y[1])l--;if(l==0)return i+1;}}
void jo(char*x,char*r,int pass){int n=0,i=-1,j=0,l;for(;;){char c=x[++i];r[j++]=c;if(!c)break;
  if(c=='{')r[j++]=pass?next(x+(++i),"{}"):1;        //jo: insert jump offsets after {(?
  if(c=='(')r[j++]=pass?next(x+(++i),"()"):1;        //on first pass make space(insert 1), second pass write jump offset
  if(c=='?')r[j++]=pass?next(x+(++i),"[]"):1;
  if(c=='[')l=i;}if(!pass)jo(r,r,1);}
U main(int n,char**a){char r[128];jo(a[1],r,0);return eval(r,0);}
