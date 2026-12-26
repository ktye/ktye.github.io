//jit based interpreter
#include<stdio.h>

/*
0 eax #0(ret/arg)   5 ebp #4
1 ecx #1            6 esi #5
2 edx #2            7 edi #6
3 ebx #3            8 r8  #7
4 esp stack         9 r9  #8
*/

//compile
typedef unsigned int U;
#define op(a,b,c,d) (a)|((b)<<8)|((c)<<16)|((d)<<24)
#define OP(a,b,c,d) u[j++]=op(a,b,c,d)
#define OP2(a,b)    OP(a,b,0,0)
#define push(a)     stack[sp++]=a
#define pop         ((stack[sp-1]>2?--r:0),stack[--sp])        //decrement register count if it's a temporary
#define incr        ((r+1>rm)?(rm=++r):++r)
#define dst         x[1+i]>='A'&&x[1+i]<='C'?x[1+i]-'A':incr    //use local or new temporary register
#define MO(s,o)     case(s):      a=pop;d=dst;OP(o,d,a,0);push(d);break;
#define MI(s,o)     case(s):b=pop;a=pop;d=dst;if(d==a){OP2(4,d);OP(3,d,d,b);OP2(4,d);}else if(d==b){OP2(4,d);OP(3,d,d,a);}else{OP(1,d,b,0);OP2(4,d);OP(3,d,d,a);}push(d);break;
#define DY(s,o)     case(s):b=pop;a=pop;d=dst;if(d!=a){if(d==b)swap(&a,&b);OP(1,d,a,0);}OP(o,d,d,b);push(d);break;
#define SR(s,o)     case(s):pop;a=pop;d=dst;b=(u[--j]>>16)&255;if(d!=a)OP(1,d,a,0);OP(o,d,b,0);push(d);break;
#define CM(s,o)     case(s):b=pop;a=pop;d=dst;OP(o,d,a,b);push(d);break;
char next(char*x,char*y){int l=1,i=0;for(;;){char c=x[++i];if(c==y[0])l++;if(c==y[1])l--;if(l==0)return i;}}
U swap(U*a,U*b){U t=*a;*a=*b;*b=t;}
U compile(char*x,U*u,U rd){U i=-1,j=0,r=2,a,b,c,d,o,sp=0,jj,jf=0,jb=0,ji=0,ii=0,rm=0;char stack[16];
 for(;;){char c=x[++i]; switch(c){
  case 0:a=pop;if(a)OP(1,0,a,0);u[j++]=0;return 0;
  case'a'...'c':push(c-'a');break;
  case'A'...'C':a=pop;if(x[i-1]>='a'&&x[i-1]<='c')OP(1,c-'A',a,0);break;
  case'0'...'9':push(d=dst);OP(2,d,c-'0',1);break;
  DY('+',3)MI('-',4)DY('*',5)SR('/',6)DY('&',7)CM('<',8)CM('=',9)CM('>',10)MO('!',11);
  case'(':jf=j;OP2(12,pop);break;
  case')':u[jf]|=(j-jf-1)<<16;break;
  case'?':ji=j;OP2(13,pop);break;
  case'[':jb=j;break;
  case']':if(ji>jb)u[ji]|=(j-ji)<<16;OP2(14,1+j-jb);break;
  case'{':a=pop;ii=1+next(x+i,"{}");d=(x[i+ii]>='A'&&x[i+ii]<='C')?x[i+ii]-'A':incr;push(d);
          jj=j;OP(15,d,a,0);if(a!=0)OP(1,0,a,0);b=compile(x+i+1,u+j,d);u[jj]|=b<<24;i+=ii-1;while(u[++j]);break;
  default:a=pop;if(rd!=a)OP(1,rd,a,0);OP(16,++rm,rd,0);u[j]=0;return rm;}}}


U dis(U u,char*di,U i){U o=u&255,d=(u>>8)&255,a=(u>>16)&255,b=(u>>24)&255;
 switch(o){
 case  1: sprintf(di,"%08x mov r%u= r%u",u,d,a);break;
 case  2: sprintf(di,"%08x lod r%u=  %u",u,d,a);break;
 case  3: sprintf(di,"%08x add r%u+=r%u",u,d,b);break;
 case  4: sprintf(di,"%08x neg r%u=-r%u",u,d,d);break;
 case  5: sprintf(di,"%08x mul r%u*=r%u",u,d,b);break;
 case  6: sprintf(di,"%08x shr r%u>>=%u",u,d,b);break;
 case  7: sprintf(di,"%08x and r%u&=r%u",u,d,b);break;
 case  8: sprintf(di,"%08x les r%u=r%u<r%u",u,d,a,b);break;
 case  9: sprintf(di,"%08x eql r%u=r%u==r%u",u,d,a,b);break;
 case 10: sprintf(di,"%08x mor r%u=%u>r%u",u,d,a,b);break;
 case 11: sprintf(di,"%08x not r%u=!r%u",u,d,a);break;
 case 12: sprintf(di,"%08x jz  !%u: %u=>%u",u,d,a,1+i+a);break;
 case 13: sprintf(di,"%08x jnz  %u: %u=>%u",u,d,a,1+i+a);break;
 case 14: sprintf(di,"%08x jmp -%u=>%u",u,d,i-d-1);break;
 case 15: sprintf(di,"%08x push %u",u,b);break;
 case 16: sprintf(di,"%08x pop  %u(%u)",u,d,a);break;
 default:sprintf(di,"%08x ??",u);}}


//evaluate
#define mo(o,s) case(o):r[d]= s r[a];break;
#define dy(o,s) case(o):r[d]s##=r[b];break;
#define sr(o)   case(o):r[d]>>=a;break;
#define cm(o,s) case(o):r[d]=r[a] s r[b];break;
U eval(U*x,U y){U i=-1,u,o,a,b,c,d,rd=0,r[9]={};r[0]=y; U stack[16],sp=0;  char di[64];
 for(;;){u=x[++i];o=u&255;d=(u>>8)&255;a=(u>>16)&255;b=(u>>24)&255;if(!o)return r[0];
//dis(u,di,i);printf("%03d %-24s |%u %u %u | %u %u %u %u %u %u\n",i,di,r[0],r[1],r[2],r[3],r[4],r[5],r[6],r[7],r[8]);
 switch(o){
  case 1:r[d]=r[a];break;
  case 2:r[d]=a;break;     dy(3,+)
  case 4:r[d]=-r[d];break; dy(5,*)sr(6)dy(7,&)cm(8,<)cm(9,==)cm(10,>)mo(11,!)
  case 12:if(!r[d])i+=a;break;
  case 13:if( r[d])i+=a;break;
  case 14:         i-=d;break;
  case 15:for(U j=0;j<b;j++)stack[sp++]=r[j];break;
  case 16:for(int j=d-1;j>=0;j--)j==a?--sp:(r[j]=stack[--sp]);break;}}}

U main(U n,char**a){U u[128];char di[64];
 compile(a[1],u,0);
//for(U i=0;u[i]!=0;i++){dis(u[i],di,i);printf("%03u %s\n",i,di);}
 return eval(u,0);}


