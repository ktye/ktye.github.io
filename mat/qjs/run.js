globalThis.JS=JSON.stringify
globalThis["$"]=x=>{let $L=(+getenv('LINES'))||20,$C=(+getenv('COLUMNS'))||80;
 return x===undefined?'undefined':ismat(x)?smat(x,$L,$C):istab(x)?stab(x,$L,$C)
 :'string'==typeof x?x:'function'==typeof x?x.toString():'bigint'==typeof x?String(x)+'n'
 :Array.isArray(x)&&x.length==2&&x.every(isnum)?znum(...x)+' ('+String(x)+')':JS(x)}

let readfile=x=>new Uint8Array(readfilebuf(x))
let us=x=>new Uint8Array(us_(x))

let plot=(...x)=>{let w=800,h=600,out="out.png",show=1,r=[],A=[];
 for(let i=0;i<x.length;i++)x[i]=="width"?(w=x[++i]):x[i]=="height"?(h=x[++i]):x[i]=="out"?(show=0,out=x[++i]):ismat(x[i])?A.push(x[i]):r.push(x[i])
 let ctx=createCtx(w,h,new Uint32Array(w*h)),cnv={getContext:x=>ctx,width:w,height:h};
 let p={Type:"xy",Lines:[]},nA=A.length;
 if(nA){if(A[0].z){p.Type="polar";A.forEach(z=>p.Lines.push({C:z}))}
       else{if(1==nA)A=[til(A[0].m),A[0]];for(let i=0;i<A.length;i+=2){let y=A[1+i],l={X:A[i]};y.z?(p.Type="ampang",l.C=y):(l.Y=y);p.Lines.push(l)}}}
 if(nA)r.splice(0,0,[p]);r.push("static");cnvplot(cnv,...r);writepng(ctx,out);if(show)showpng();}

globalThis.x=til(10);
globalThis.y=randn(10);
globalThis.u=us("abc");
