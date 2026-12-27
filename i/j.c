//jit based interpreter
#include<stdio.h>
#include<string.h>
#include<sys/mman.h>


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


U dis(U u,char*di,U i){U o=u&255,d=(u>>8)&255,a=(u>>16)&255,b=(u>>24)&255;
 switch(o){
 case  1: sprintf(di,"%08x mov r%u= r%u",u,d,a);break;
 case  2: sprintf(di,"%08x lod r%u=  %u",u,d,a);break;
 case  3: sprintf(di,"%08x add r%u+=r%u",u,d,b);break;
 case  4: sprintf(di,"%08x neg r%u=-r%u",u,d,d);break;
 case  5: sprintf(di,"%08x mul r%u*=r%u",u,d,b);break;
 case  6: sprintf(di,"%08x shr r%u>>=%u",u,d,a);break;
 case  7: sprintf(di,"%08x and r%u&=r%u",u,d,b);break;
 case  8: sprintf(di,"%08x eql r%u=r%u==r%u",u,d,a,b);break;
 case  9: sprintf(di,"%08x jz  !%u: %u=>%u",u,d,a,1+i+a);break;
 case 10: sprintf(di,"%08x jnz  %u: %u=>%u",u,d,a,1+i+a);break;
 case 11: sprintf(di,"%08x jmp -%u=>%u",u,d,i-d-1);break;
 case 12: sprintf(di,"%08x push %u",u,b);break;
 case 13: sprintf(di,"%08x pop  %u(%u)",u,d,a);break;
 default:sprintf(di,"%08x ??",u);}}


//assemble (use registers 0..9 omit r4)
#define as(x) A[j++]=x;
#define ax(x) as(0x##x)
#define ai(x) as(x&255)as((x>>8)&255)as((x>>16)&255)as((x>>24)&255)
#define ra    if(a>3)++a
#define rb    if(b>3)++b
#define rd    if(d>3)++d
#define d7    (d&7)
#define rx(a,b) r=0x40|((a>>3)<<2)|(b>>3);if(r!=0x40)as(r)
#define mr(a,b) as(0xc0|((a&7)<<3)|(b&7))
U assemble(U*x,char*A){U i=-1,j=0,o,a,b,c,d,u,r,k=0,J[512],K[512];ax(89)ax(f8)
char di[64];
 for(;;){u=x[++i];o=u&255;d=(u>>8)&255;a=(u>>16)&255;b=(u>>24)&255;
 if(!o){                            //set forward jump offsets and return
  for(i=0;i<k;i++){a=K[i]>>16;b=K[i]&0xffff;d=J[a]-4;a=J[a+b]-J[a];
   A[d++]=a&255;A[d++]=(a>>8)&255;A[d++]=(a>>16)&255;A[d]=(a>>24)&255;}
  ax(c3);return j;}
 switch(o){
 case  1:rd;ra;rx(a,d)ax(89)mr(a,d)break;               //mov r r
 case  2:rd;if(d>7)ax(41)as(0xb8+d7)ai(a)break;         //mov r imm
 case  3:rd;rb;rx(b,d)as(1)mr(b,d)break;                //add r r 
 case  4:rd;if(d>7)ax(41)ax(f7)as(0xd8|d)break;         //neg r
 case  5:rd;rb;rx(d,b)ax(0f)ax(af)mr(d,b)break;         //imul r r
 case  6:rd;ra;if(d>7)ax(41)ax(c1)as(0xe8|d7)as(a)break;//shr r imm
 case  7:rd;rb;rx(b,d)ax(21)mr(b,d)break;               //and r r 
 case  8:rd;ra;rb;rx(b,a)ax(39)mr(b,a)                  //cmp r r
        rx(0,d)ax(0f)ax(94)mr(0,d)                      //sete d8
        rx(d,b)ax(0f)ax(b6)mr(d,d)break;                //movzx edx dl
 case  9:case 10:rd;if(d>7)ax(45)ax(85)mr(d,d)          //test r r
        ax(0f)as(123+o)ai(0)K[k++]=(i<<16)|a;break;     //jz(9) jnz(10)
 case 11:ax(e9)a=J[i-d-1]-J[i-1]+5;ai(a);break;         //jmp back (target-jump+5)
 case 12:for(c=0;c<b;c++){d=c;rd;if(d>7)ax(41)as(0x50+d7);}break;  //push
 case 13:for(c=d;c!=0;c--){
	 b=c-1;rb;if(c==1+a){ax(48)ax(83)ax(c4)ax(08)}   //add rsp 8
         else{if(b>7)ax(41)as(0x58+(b&7))}}break;}       //pop
 J[i]=j;}}

U exec(char*b,U n){void*m=mmap(NULL,8192,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS,-1,0);
 memcpy(m,b,n);mprotect(m,8192,PROT_READ|PROT_EXEC);
 return((U(*)(void))m)();}

//evaluate
#undef rd
#define dy(o,s) case(o):r[d]s##=r[b];break;
#define sr(o)   case(o):r[d]>>=a;break;
#define eq(o)   case(o):r[d]=r[a]==r[b];break;
U eval(U*x,U y){U i=-1,u,o,a,b,c,d,rd=0,r[9]={};r[0]=y; U stack[16],sp=0;  char di[64];
 for(;;){u=x[++i];o=u&255;d=(u>>8)&255;a=(u>>16)&255;b=(u>>24)&255;if(!o)return r[0];
//dis(u,di,i);printf("%03d %-24s |%u %u %u | %u %u %u %u %u %u\n",i,di,r[0],r[1],r[2],r[3],r[4],r[5],r[6],r[7],r[8]);
 switch(o){
  case  1:r[d]=r[a];break;
  case  2:r[d]=a;break;     dy(3,+)
  case  4:r[d]=-r[d];break; dy(5,*)sr(6)dy(7,&)eq(8)
  case  9:if(!r[d])i+=a;break;
  case 10:if( r[d])i+=a;break;
  case 11:         i-=d;break;
  case 12:for(U j=0;j<b;j++)stack[sp++]=r[j];break;
  case 13:for(int j=d-1;j>=0;j--)j==a?--sp:(r[j]=stack[--sp]);break;}}}

U main(U n,char**a){U u[128];char b[1024],di[64];
 compile(a[1],u,0);
// for(U i=0;u[i]!=0;i++){dis(u[i],di,i);printf("%03u %s\n",i,di);}
 n=assemble(u,b);
// FILE*f=fopen("out.bin","wb");fwrite(b,1,n,f);fclose(f);
 //return eval(u,0);
 return exec(b,n);
 }


