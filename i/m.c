//compile
typedef unsigned int U;
#define op(a,b,c,d) (a)|((b)<<8)|((c)<<16)|((d)<<24)
#define OP(a,b,c,d) u[j++]=op(a,b,c,d)
#define OP2(a,b)    OP(a,b,0,0)
#define MV(a,b)     if((a)!=(b))OP(1,a,b,0)
#define push(a)     stack[sp++]=a
#define pop         ((stack[sp-1]>2?--r:0),stack[--sp])        //decrement register count if it's a temporary
#define incr        ((r+1>rm)?(rm=++r):++r)
#define dst         x[1+i]>='A'&&x[1+i]<='C'?x[1+i]-'A':incr    //use local or new temporary register
#define MI(s,o)     case(s):b=pop;a=pop;d=dst;if(d==a){OP2(4,d);OP(3,d,d,b);OP2(4,d);}else if(d==b){OP2(4,d);OP(3,d,d,a);}else{OP(1,d,b,0);OP2(4,d);OP(3,d,d,a);}push(d);break;
#define DY(s,o)     case(s):b=pop;a=pop;d=dst;if(d!=a){if(d==b)swap(&a,&b);MV(d,a);}OP(o,d,d,b);push(d);break;
#define SR(s,o)     case(s):pop;a=pop;d=dst;b=(u[--j]>>16)&255;MV(d,a);OP(o,d,b,0);push(d);break;
#define EQ(s,o)     case(s):b=pop;a=pop;d=dst;OP(o,d,a,b);push(d);break;
char next(char*x,char*y){int l=1,i=0;for(;;){char c=x[++i];if(c==y[0])l++;if(c==y[1])l--;if(l==0)return i;}}
U swap(U*a,U*b){U t=*a;*a=*b;*b=t;}
U compile(char*x,U*u,U rd){U i=-1,j=0,r=2,a,b,c,d,o,sp=0,jj,jf=0,jb=0,ji=0,ii=0,rm=0;char stack[16];
 for(;;){char c=x[++i]; switch(c){
  case 0:a=pop;MV(0,a);u[j++]=0;return 0;
  case'a'...'c':push(c-'a');break;
  case'A'...'C':a=pop;if(x[i-1]>='a'&&x[i-1]<='c')MV(c-'A',a);break;
  case'0'...'9':push(d=dst);OP(2,d,c-'0',0);break;
  DY('+',3)MI('-',4)DY('*',5)SR('/',6)DY('&',7)EQ('=',8)
  case'!':break;
  case'(':jf=j;OP2(9+(x[i-1]=='!'),pop);break;
  case')':u[jf]|=(j-jf-1)<<16;break;
  case'?':ji=j;OP2(10-(x[i-1]=='!'),pop);break;
  case'[':jb=j;break;
  case']':if(ji>jb)u[ji]|=(j-ji)<<16;OP2(11,1+j-jb);break;
  case'{':a=pop;ii=1+next(x+i,"{}");d=(x[i+ii]>='A'&&x[i+ii]<='C')?x[i+ii]-'A':incr;push(d);
          jj=j;OP2(12,d);MV(0,a);b=compile(x+i+1,u+j,d);u[jj]|=b<<24;i+=ii-1;while(u[++j]);break;
  default:a=pop;MV(rd,a);OP(13,++rm,rd,0);u[j]=0;return rm;}}}

//evaluate
#define dy(o,s) case(o):r[d]s##=r[b];break;
#define sr(o)   case(o):r[d]>>=a;break;
#define eq(o)   case(o):r[d]=r[a]==r[b];break;
U eval(U*x,U y){U i=-1,u,o,a,b,c,d,rd=0,r[9]={};r[0]=y; U stack[16],sp=0;
 for(;;){u=x[++i];o=u&255;d=(u>>8)&255;a=(u>>16)&255;b=(u>>24)&255;if(!o)return r[0];
 switch(o){
  case  1:r[d]=r[a];break;
  case  2:r[d]=a;break;     dy(3,+)
  case  4:r[d]=-r[d];break; dy(5,*)sr(6)dy(7,&)eq(8)
  case  9:if(!r[d])i+=a;break;
  case 10:if( r[d])i+=a;break;
  case 11:         i-=d;break;
  case 12:for(U j=0;j<b;j++)stack[sp++]=r[j];break;
  case 13:for(int j=d-1;j>=0;j--)j==a?--sp:(r[j]=stack[--sp]);break;}}}
U main(U n,char**a){U u[128];compile(a[1],u,0);return eval(u,0);}
