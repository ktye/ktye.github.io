package main
import("fmt";"os";"strings")
var F byte = 'A'
func close(s, c string, a int) int { n:=1; for i:=a;i<len(s);i++{ if s[i]==c[0]{n++;}; if s[i]==c[1]{n--;}; if n==0 {return i}; }; return len(s); }
func lambda(f, p string) {fmt.Println("long "+f+"(long x){"+format(p)+"}") }
func br(s string) string { if s[0]=='(' { return s; }; return "(" + s + ")" }
func format(p string)string{
 var stack []string
 var vars string = "X"
 push := func(s string) { stack = append(stack, s) }
 pop  := func() string  { r := stack[len(stack)-1]; stack=stack[:len(stack)-1]; return r; }
 ret := func() string { a := pop(); push("return "+a+";"); return strings.Join(stack, ";") }
 for i := 0;i<len(p); i++ { c:=p[i];s:=string(c);
  switch {
  case c >= 'a' && c <= 'z': push(s)
  case c >= 'A' && c <= 'Z': push(string('a'+c-'A')+"="+pop()+";"); if !strings.Contains(vars,s) { vars += s; }
  case c >= '0' && c <= '9': push(s)
  case c == '+': a := pop(); push("(" + pop() + s    + a + ")")
  case c == '-': a := pop(); push("(" + pop() + s    + a + ")")
  case c == '*': a := pop(); push("(" + pop() + s    + a + ")")
  case c == '&': a := pop(); push("(" + pop() + s    + a + ")")
  case c == '/': a := pop(); push("(" + pop() + ">>" + a + ")")
  case c == '<': a := pop(); push("(" + pop() + "<"  + a + ")")
  case c == '=': a := pop(); push("(" + pop() + "==" + a + ")")
  case c == '>': a := pop(); push("(" + pop() +  ">" + a + ")")
  case c == '!': push("(!" + pop() + ")")
  case c == '?': push("if" + br(pop()) + "break")
  case c == '(': push("if" + br(pop()) + "{")
  case c == ')': a := pop(); push(pop()+a+"}")
  case c == '[': push("for(;;){")
  case c == ']': a := pop(); push(pop()+a+"}")
  case c == '{': f := string(F); F++; j:=close(p,"{}",1+i); lambda(f,p[1+i:j]); push(f); i=j-1;
  case c == '}': push(pop() + br(pop()))
  default: goto Q;
  }
 }
Q:
 if len(vars) > 1 { stack = append([]string{"long "+strings.Join(strings.Split(strings.ToLower(vars[1:]),""),",")}, stack...) }
 return ret()
}
func main() {
	p := os.Args[1]
	fmt.Println("long main(){"+format(p)+"}")
}
/*
int s[99],sp=0;int pop(void){return s[--sp];}void push(int x){s[sp++]=x;}
int clos(char*x,int i,int a,int b){int y=1,c;while(c=x[++i],y)c==a?++y:c==b?--y:0;return i;}
int intr(char*x,int f,int y){int v[26],i=-1,c,a,b,l;if(f)v[23]=y;  printf("intr %s (f=%d) y=%d\n",x,f,y);
 for(;;){c=x[++i];printf("i=%d c=%c\n",i,c); switch(c){
  case'(':b=clos(x,i,'(',')');if(a)a=eval(x+i+1);i=b;break; //if
  case'{':push(a);a=1+i;i=clos(x,i,'{','}');printf("lambda %d\n",a);break;          //lambda
  case'.':b=pop();a=call(x+b,a);break;                      //call
  case'[':l=i;break;                                        //loop
  case']':i=l;break;
  case':':i=clos(x,i,'[',']');break;                        //break
  default: return a;
 }}}
int main(int n,char**a){return eval(n>1?a[1]:"{0A1I[xi>(:)ai+A1i+I]}9.");}
*/
