//(1)register based interpreter
#include<stdio.h>
typedef unsigned int U;
#define op(a,b,c,d) (a)|((b)<<8)|((c)<<16)|((d)<<24)
#define op3(a,b,c)  op(a,b,c,0)
#define op2(a,b)    op(a,b,0,0)
char next(char*x,char*y){int l=1,i=0;for(;;){char c=x[++i];if(c==y[0])l++;if(c==y[1])l--;if(l==0)return i;}}
U compile(char*x,U*u){U i=-1,j=0,p=2,a=0,b=0,c,J=0;char jmp[16];
 for(;;){char c=x[++i]; switch(c){
  case'a'...'c':u[j++]=op3(0,++p,c-'a');break;     //mov
  case'A'...'C':u[j++]=op3(0,c-'A',p--);break;
  case'0'...'9':u[j++]=op3(1,++p,c-'0');break;     //load
  case'+'      :u[j++]=op(2,p-1,p-1,p);p--;break;   //add
  case'-'      :u[j++]=op(3,p-1,p-1,p);p--;break;
  case'*'      :u[j++]=op(4,p-1,p-1,p);p--;break;
  case'/'      :u[j++]=op(5,p-1,p-1,p);p--;break;
  case'&'      :u[j++]=op(6,p-1,p-1,p);p--;break;
  case'<'      :u[j++]=op(7,p-1,p-1,p);p--;break;
  case'='      :u[j++]=op(8,p-1,p-1,p);p--;break;
  case'>'      :u[j++]=op(9,p-1,p-1,p);p--;break;
  case'!'      :u[j++]=op3(10,p,p);break;
  case'('      :u[j++]=op3(11,p,0);jmp[J++]=j;break;
  case')'      :u[jmp[J--]]|=j<<16;break;         //store jump target
  case'{'      :u[j++]=op2(12,p);j+=compile(x+i+1,u+j);i=next(x+i,"{}");break;
  case'['      :a=j;break;
  case'?'      :b=j;break;u[j++]=op2(13,0);break;
  case']'      :u[j++]=op2(14,a);if(b>a)u[b]|=(j-1)<<16; break;
  default      :u[j++]=op2(15,p);return j;
 }}return j;}
U main(U n,char**a){U u[128];n=compile(a[1],u);
 for(int i=0;i<n;i++)printf("%08x %u\n",u[i],u[i]);
 return 0;}
