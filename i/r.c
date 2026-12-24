//register based interpreter
#include<stdio.h>
typedef unsigned int U;

U dis(U u,char*c){U o=u&255,d=(u>>8)&255,a=(u>>16)&255,b=(u>>24)&255;
 switch(o){
  case  0: sprintf(c,"null");break;
  case  1: sprintf(c,"r%u = r%u",d,a);break;
  case  2: sprintf(c,"r%u = lit %u",d,a);break;
  case  3: sprintf(c,"r%u = r%u + r%u",d,a,b);break;
  case  4: sprintf(c,"r%u = r%u - r%u",d,a,b);break;
  case  5: sprintf(c,"r%u = r%u * r%u",d,a,b);break;
  case  6: sprintf(c,"r%u = r%u >>r%u",d,a,b);break;
  case  7: sprintf(c,"r%u = r%u & r%u",d,a,b);break;
  case  8: sprintf(c,"r%u = r%u < r%u",d,a,b);break;
  case  9: sprintf(c,"r%u = r%u ==r%u",d,a,b);break;
  case 10: sprintf(c,"r%u = r%u > r%u",d,a,b);break;
  case 11: sprintf(c,"r%u = ! r%u",d,a);break;
  case 12: sprintf(c,"if(!r%u)jp %u",d,a);break;
  case 13: sprintf(c,"if( r%u)jp %u",d,a);break;
  case 14: sprintf(c,"jp -%u",d);break;
  case 15: sprintf(c,"r%u = call r%u j%u",d,a,b);break;
  case 16: sprintf(c,"ret r%u",d);break;
  default: sprintf(c,"? op=%u",o);}}
 
#define op(a,b,c,d) (a)|((b)<<8)|((c)<<16)|((d)<<24)
#define op2(a,b)    op(a,b,0,0)
#define push(a)     stack[sp++]=a
#define pop         ((stack[sp-1]>2?--r:0),stack[--sp])        //decrement register count if it's a temporary
#define dst         x[1+i]>='A'&&x[1+i]<='C'?x[1+i]-'A':++r    //use local or new temporary register
#define MO(s,o)     case(s):      a=pop;d=dst;u[j++]=op(o,d,a,0);push(d);break;
#define DY(s,o)     case(s):b=pop;a=pop;d=dst;u[j++]=op(o,d,a,b);push(d);break;
char next(char*x,char*y){int l=1,i=0;for(;;){char c=x[++i];if(c==y[0])l++;if(c==y[1])l--;if(l==0)return i;}}
U compile(char*x,U*u){U i=-1,j=0,r=2,a,b,c,d,sp=0,jf=0,jb=0,ji=0,ii=0;char stack[16];
 for(;;){char c=x[++i]; //printf("c=%c r=%d sp=%u\n",c, r,sp);
 switch(c){
  case'a'...'c':push(c-'a');break;                          //generates no instruction
  case'A'...'C':a=pop;if(x[i-1]>='a'&&x[i-1]<='c')u[j++]=op(1,c-'A',a,0);break; //register move
  case'0'...'9':push(d=dst);u[j++]=op(2,d,c-'0',1);break;   //load literal into register r
  DY('+',3)DY('-',4)DY('*',5)DY('/',6)DY('&',7)DY('<',8)DY('=',9)DY('>',10)MO('!',11);
  case'(':jf=j;u[j++]=op2(12,pop);break;                //jump forward if false(offset is written later)
  case')':u[jf]|=(j-jf-1)<<16;break;                    //update offset
  case'?':ji=j;u[j++]=op2(13,pop);break;                //jump forward if true
  case'[':jb=j;break;
  case']':if(ji>jb)u[ji]|=(j-ji)<<16;u[j++]=op2(14,1+j-jb);break;
  case'{':a=pop;ii=1+next(x+i,"{}");
          d=(x[i+ii]>='A'&&x[i+ii]<='C')?x[i+ii]-'A':++r;push(d);
          u[j++]=op(15,d,a,0);b=compile(x+i+1,u+j);u[j-1]|=b<<24;i+=ii-1;j+=b;break;
  default:u[j++]=op2(16,pop);return j;}}}


#define mo(o,s) case(o):r[d]=     s r[a];break;
#define dy(o,s) case(o):r[d]=r[a] s r[b];break;
U eval(U*x,U y){U i=-1,u,o,a,b,c,d,r[9]={};r[0]=y; //char ins[64]; printf(">%u\n",y);
 for(;;){u=x[++i];o=u&255;d=(u>>8)&255;a=(u>>16)&255;b=(u>>24)&255;if(!o)return r[3];
//dis(u,ins);printf("%-16s %03u %08x | %d %d %d|%d %d %d  %d %d %d\n",ins,i,u,r[0],r[1],r[2],r[3],r[4],r[5],r[6],r[7],r[8]);
 switch(o){
  case 1:r[d]=r[a];break;
  case 2:r[d]=a;break; 
dy(3,+)dy(4,-)dy(5,*)dy(6,>>)dy(7,&)dy(8,<)dy(9,==)dy(10,>)mo(11,!)
  case 12:if(!r[d])i+=a;break;
  case 13:if( r[d])i+=a;break;
  case 14:         i-=d;break;
  case 15:r[d]=eval(x+i+1,r[a]);i+=b;break;
  case 16:return r[d];}}}
U main(U n,char**a){U u[128];compile(a[1],u);return eval(u,0);}
