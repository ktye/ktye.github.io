#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <cairo/cairo.h>
#include "quickjs.h"

#define J JSValue
#define JC JSValueConst
#define JX JSContext
#define JU JS_UNDEFINED
#define RE return JS_EXCEPTION
#define JE(x) if(JS_IsException(x))RE
#define JP JS_GetPropertyStr
#define JSP JS_SetPropertyStr
#define JG JS_GetGlobalObject
#define JF JS_ToFloat64
#define JI JS_ToInt32
#define CRE Ctx*ctx=JS_GetOpaque2(js,this,ctxid);if(!ctx)RE
#define Jstr JS_ToCString
#define CS ctx->s
#define CR ctx->r
#define CB ctx->b

typedef struct{cairo_surface_t*s;cairo_t*r;J b;uint32_t*px;int w;int h;} Ctx; static JSClassID ctxid;
static void ctx_final(JSRuntime*rt,J v){Ctx*ctx=JS_GetOpaque(v,ctxid);if(!ctx)return;if(CR)cairo_destroy(CR);if(CS)cairo_surface_destroy(CS);JS_FreeValueRT(rt,CB);free(ctx);}

static int parsecolor(JX*js,J value,double*r,double*g,double*b){const char*s=Jstr(js,value);if(!s)return -1;
 if(!strcmp(s,"black")){JS_FreeCString(js,s);*r=0.0;*g=0.0;*b=0.0;return 0;}if(!strcmp(s,"white")){JS_FreeCString(js,s);*r=1.0;*g=1.0;*b=1.0;return 0;}
 if(strlen(s)!=7||s[0]!='#'){JS_FreeCString(js,s);return -1;}char*e=NULL;unsigned long rgb=strtoul(s+1,&e,16);int ok=e==s+7&&*e=='\0';JS_FreeCString(js,s);if(!ok)return -1;
 *r=((rgb>>16)&255)/255.0;*g=((rgb>>8)&255)/255.0;*b=(rgb&255)/255.0;return 0;}
static J fillRect(JX*js,JC this,int n,JC*a){CRE;if(n<4)return JS_ThrowTypeError(js,"fillRect");
 double x,y,w,h;if(JF(js,&x,a[0])<0||JF(js,&y,a[1])<0||JF(js,&w,a[2])<0||JF(js,&h,a[3])<0){RE;}
 J c=JP(js,this,"fillStyle");JE(c);
 double r,g,b;int ok=parsecolor(js,c,&r,&g,&b);JS_FreeValue(js,c);if(ok<0){return JS_ThrowTypeError(js,"fillStyle");}
 cairo_set_source_rgb(CR,r,g,b);cairo_rectangle(CR,x,y,w,h);cairo_fill(CR);cairo_surface_flush(CS);return JU;}
static J beginPath(JX*js,JC this,int n,JC*a){CRE;cairo_new_path(CR);return JU;}static J closePath(JX*js,JC this,int n,JC*a){CRE;cairo_close_path(CR);return JU;}
static J moveTo(JX*js,JC this,int n,JC*a){CRE;if(n<2)return JS_ThrowTypeError(js,"moveTo");double x,y;if(JF(js,&x,a[0])<0||JF(js,&y,a[1])<0)RE;cairo_move_to(CR,x,y);return JU;}
static J lineTo(JX*js,JC this,int n,JC*a){CRE;if(n<2)return JS_ThrowTypeError(js,"lineTo");double x,y;if(JF(js,&x,a[0])<0||JF(js,&y,a[1])<0)RE;cairo_line_to(CR,x,y);return JU;}
static J stroke(JX*js,JC this,int n,JC*a){CRE;J c=JP(js,this,"strokeStyle");JE(c);
 J lw=JP(js,this,"lineWidth");JE(lw);double l;int ok=JF(js,&l,lw);JS_FreeValue(js,lw);if(ok<0)RE;cairo_set_line_width(CR,l<1?1:l);
 double r,g,b;ok=parsecolor(js,c,&r,&g,&b);JS_FreeValue(js,c);if(ok<0)return JS_ThrowTypeError(js,"strokeStyle");cairo_set_source_rgb(CR,r,g,b);cairo_stroke(CR);cairo_surface_flush(CS);return JU;}
static J fill(JX*js,JC this,int n,JC*a){CRE;J c=JP(js,this,"fillStyle");JE(c);double r,g,b;int ok=parsecolor(js,c,&r,&g,&b);JS_FreeValue(js,c);if(ok<0)return JS_ThrowTypeError(js,"fillStyle");cairo_set_source_rgb(CR,r,g,b);cairo_fill(CR);cairo_surface_flush(CS);return JU;}
static J arc(JX*js,JC this,int n,JC*a){CRE;if(n<5)return JS_ThrowTypeError(js,"arc");double x,y,r;if(JF(js,&x,a[0])<0||JF(js,&y,a[1])<0||JF(js,&r,a[2])<0)RE;cairo_arc(CR,x,y,r,0.0,6.28318530718);return JU;}
static J save(JX*js,JC this,int n,JC*a){CRE;cairo_save(CR);return JU;}static J restore(JX*js,JC this,int n,JC*a){CRE;cairo_restore(CR);return JU;}static J clip(JX*js,JC this,int n,JC*a){CRE;cairo_clip(CR);return JU;}
static J translate(JX*js,JC this,int n,JC*a){CRE;if(n<2)return JS_ThrowTypeError(js,"translate");double x,y;if(JF(js,&x,a[0])<0||JF(js,&y,a[1])<0)RE;cairo_translate(CR,x,y);return JU;}
static J rotate(JX*js,JC this,int n,JC*a){CRE;if(n<1)return JS_ThrowTypeError(js,"rotate");double x;if(JF(js,&x,a[0])<0)RE;cairo_rotate(CR,x);return JU;}
static J measureText(JX*js,JC this,int n,JC*a){CRE;if(n<1)return JS_ThrowTypeError(js,"measureText");const char *t=Jstr(js,a[0]);if(!t)RE;
 J fv=JP(js,this,"font");if(JS_IsException(fv)){JS_FreeCString(js,t);RE;};const char *f=JS_ToCString(js,fv);JS_FreeValue(js,fv);if(!f){JS_FreeCString(js,t);RE;};char*e=NULL;double fs=strtod(f,&e);JS_FreeCString(js,f);if(e==f||fs<=0)fs=10;
 cairo_select_font_face(CR,"monospace",CAIRO_FONT_SLANT_NORMAL,CAIRO_FONT_WEIGHT_NORMAL);cairo_set_font_size(CR,fs);cairo_text_extents_t te;cairo_font_extents_t fe;
 cairo_text_extents(CR,t,&te);cairo_font_extents(CR,&fe);JS_FreeCString(js,t);J r=JS_NewObject(js);if(JS_IsException(r))return r;
 JSP(js,r,"fontBoundingBoxAscent",   JS_NewFloat64(js,fe.ascent));     JSP(js,r,"fontBoundingBoxDescent",  JS_NewFloat64(js,fe.descent));
 JSP(js,r,"actualBoundingBoxLeft",   JS_NewFloat64(js,-te.x_bearing)); JSP(js,r,"actualBoundingBoxRight",  JS_NewFloat64(js,te.x_bearing+te.width));
 JSP(js,r,"actualBoundingBoxAscent", JS_NewFloat64(js,-te.y_bearing)); JSP(js,r,"actualBoundingBoxDescent",JS_NewFloat64(js,te.y_bearing+te.height));
 JSP(js,r,"width",                   JS_NewFloat64(js,te.x_advance));  return r;}
static J fillText(JX*js,JC this,int n,JC*a){CRE;if(n<3)return JS_ThrowTypeError(js,"fillText");double x,y;if(JF(js,&x,a[1])<0||JF(js,&y,a[2])<0)RE;
 const char*t=Jstr(js,a[0]);if(!t)RE;J f=JP(js,this,"font");if(JS_IsException(f)){JS_FreeCString(js,t);RE;}
 const char*s=Jstr(js,f);JS_FreeValue(js,f);if(!s){JS_FreeCString(js,t);RE;};char *e=NULL;double fs=strtod(s,&e);
 if(e==s||fs<=0){JS_FreeCString(js,s);JS_FreeCString(js,t);return JS_ThrowTypeError(js, "parse .font");};JS_FreeCString(js,s);
 J bv=JP(js,this,"textBaseline");if(JS_IsException(bv)){JS_FreeCString(js,t);RE;}
 const char *bl=Jstr(js,bv);JS_FreeValue(js,bv);if(!bl){JS_FreeCString(js,t);RE;}
 J av=JP(js,this,"textAlign");if(JS_IsException(av)){JS_FreeCString(js,bl);JS_FreeCString(js,t);RE;}
 const char*al=Jstr(js,av);JS_FreeValue(js,av);if(!al){JS_FreeCString(js,bl);JS_FreeCString(js,t);RE;}
 cairo_select_font_face(CR,"monospace",CAIRO_FONT_SLANT_NORMAL,CAIRO_FONT_WEIGHT_NORMAL);cairo_set_font_size(CR,fs);
 cairo_text_extents_t ex;cairo_text_extents(CR,t,&ex);
 x-=(!strcmp(al,"center"))?ex.x_advance/2.0:(!strcmp(al,"right"))?ex.x_advance:0.0;
 y-=(!strcmp(bl,"top"))?ex.y_bearing:(!strcmp(bl,"middle"))?ex.y_bearing+ex.height/2.0:ex.y_bearing+ex.height;
 cairo_set_source_rgb(CR,0,0,0);cairo_move_to(CR,x,y);cairo_show_text(CR,t);cairo_surface_flush(CS);
 JS_FreeCString(js,al);JS_FreeCString(js,bl);JS_FreeCString(js,t);return JU;}
static J reset(JX*js,JC this,int n,JC*a){CRE;memset(ctx->px,0,(size_t)ctx->w*(size_t)ctx->h*sizeof(uint32_t));
 cairo_surface_mark_dirty(CS);cairo_destroy(CR);CR=cairo_create(CS);if(cairo_status(CR)!=CAIRO_STATUS_SUCCESS)return JS_ThrowInternalError(js,"cannot reset");
 JSP(js,this,"fillStyle",   JS_NewString(js,"#000000"));JSP(js,this,"strokeStyle",JS_NewString(js,"#000000"));
 JSP(js,this,"lineWidth",   JS_NewFloat64(js,1.0));     JSP(js,this,"font",       JS_NewString(js,"12px monospace"));
 JSP(js,this,"textBaseline",JS_NewString(js,"bottom")); JSP(js,this,"textAlign",  JS_NewString(js,"left")); return JU;}
static J rect(JX*js,JC this,int n,JC*a){CRE;if(n<4)return JS_ThrowTypeError(js,"rect");double x,y,w,h;if(JF(js,&x,a[0])<0||JF(js,&y,a[1])<0||JF(js,&w,a[2])<0||JF(js,&h,a[3])<0)RE;cairo_rectangle(CR,x,y,w,h);return JU;}

static const JSCFunctionListEntry funcs[]={
 JS_CFUNC_DEF("fillRect",   4,fillRect), JS_CFUNC_DEF("beginPath",  0,beginPath), JS_CFUNC_DEF("closePath",  0,closePath),
 JS_CFUNC_DEF("moveTo",     2,moveTo),   JS_CFUNC_DEF("lineTo",     2,lineTo),    JS_CFUNC_DEF("stroke",     0,stroke),
 JS_CFUNC_DEF("fill",       0,fill),     JS_CFUNC_DEF("arc",        5,arc),       JS_CFUNC_DEF("save",       0,save),
 JS_CFUNC_DEF("restore",    0,restore),  JS_CFUNC_DEF("clip",       0,clip),      JS_CFUNC_DEF("translate",  2,translate),
 JS_CFUNC_DEF("rotate",     1,rotate),   JS_CFUNC_DEF("fillText",   3,fillText),  JS_CFUNC_DEF("measureText",3,measureText),
 JS_CFUNC_DEF("reset",      0,reset),    JS_CFUNC_DEF("rect",       0,rect),
};

static J createCtx(JX*js,JC this,int n,JC*a){int w,h;if(n<3)return JS_ThrowTypeError(js,"createCtx");if(JI(js,&w,a[0])<0||JI(js,&h,a[1])<0)RE;
 if(w<=0||h<=0){return JS_ThrowRangeError(js,"width,height>0");}
 J g=JG(js),u=JP(js,g,"Uint32Array");JS_FreeValue(js,g);JE(u);
 int iu=JS_IsInstanceOf(js,a[2],u);JS_FreeValue(js,u);if(iu<0)RE;if(!iu){return JS_ThrowTypeError(js, "pixels are not uint32s");}
 size_t off=0,sz=0,bs=0;J buf=JS_GetTypedArrayBuffer(js,a[2],&off,&sz,&bs);JE(buf);
 if(bs!=sizeof(uint32_t)){JS_FreeValue(js,buf);return JS_ThrowTypeError(js,"uint32 element size");}
 if((size_t)w>SIZE_MAX/(size_t)h/sizeof(uint32_t)){JS_FreeValue(js,buf);return JS_ThrowRangeError(js,"image dimensions");}
 size_t req=(size_t)w*(size_t)h*sizeof(uint32_t);if(sz<req){JS_FreeValue(js,buf);return JS_ThrowRangeError(js, "pixel buffer is too small");}
 size_t bks=0;uint8_t*bk=JS_GetArrayBuffer(js,&bks,buf);
 if(!bk||off>bks||req>bks-off){JS_FreeValue(js,buf);return JS_ThrowTypeError(js,"invalid(detached) buffer");}
 Ctx*ctx=calloc(1,sizeof(*ctx));if(!ctx){JS_FreeValue(js,buf);return JS_ThrowOutOfMemory(js);}
 CB=buf;ctx->px=(uint32_t*)(bk+off);ctx->w=w;ctx->h=h;int st=w*(int)sizeof(uint32_t);
 CS=cairo_image_surface_create_for_data((unsigned char*)ctx->px,CAIRO_FORMAT_ARGB32,w,h,st);
 if(cairo_surface_status(CS)!=CAIRO_STATUS_SUCCESS){cairo_surface_destroy(CS);JS_FreeValue(js,CB);free(ctx);return JS_ThrowInternalError(js,"could not create surface");}
 CR=cairo_create(CS);if(cairo_status(CR)!=CAIRO_STATUS_SUCCESS){cairo_destroy(CR);cairo_surface_destroy(CS);JS_FreeValue(js,CB);free(ctx);return JS_ThrowInternalError(js,"could not create context");}
 J o=JS_NewObjectClass(js,ctxid);if(JS_IsException(o)){cairo_destroy(CR);cairo_surface_destroy(CS);JS_FreeValue(js,CB);free(ctx);return o;}
 JS_SetOpaque(o,ctx);JSP(js,o,"width",JS_NewInt32(js,w));JSP(js,o,"height",JS_NewInt32(js,h));JSP(js,o,"lineWidth",JS_NewFloat64(js,1.0));
 JSP(js,o,"strokeStyle",JS_NewString(js,"#000000"));JSP(js,o,"fillStyle",JS_NewString(js,"#000000"));JSP(js,o,"font",JS_NewString(js,"12px monospace"));
 JSP(js,o,"textBaseline",JS_NewString(js,"bottom"));JSP(js,o,"textAlign",JS_NewString(js,"left"));return o;}
static int regctx(JX*js){JSRuntime*rt=JS_GetRuntime(js);JS_NewClassID(&ctxid);
 JSClassDef class_def={.class_name="DrawContext",.finalizer=ctx_final};if(JS_NewClass(rt,ctxid,&class_def)<0)return -1;
 J p=JS_NewObject(js);if(JS_SetPropertyFunctionList(js,p,funcs,sizeof(funcs)/sizeof(funcs[0]))<0){JS_FreeValue(js,p);return -1;}
 JS_SetClassProto(js,ctxid,p);J g=JG(js);J f=JS_NewCFunction(js,createCtx,"createCtx",3);int rc=JSP(js,g,"createCtx",f);
 JS_FreeValue(js,g);return rc;}
static void printexception(JX*js){J e=JS_GetException(js);const char*c=Jstr(js,e);fprintf(stderr,"%s\n",c?c:"??");if(c)JS_FreeCString(js,c);J s=JP(js,e,"stack");
 if(!JS_IsException(s)&&!JS_IsUndefined(s)){const char *t=JS_ToCString(js,s);if(t){fprintf(stderr,"%s\n",t);JS_FreeCString(js,t);JS_FreeValue(js,s);JS_FreeValue(js,e);return;}}
 JS_FreeValue(js,s);const char *t=JS_ToCString(js,e);fprintf(stderr, "jserror: %s\n",t?t:"??");if(t)JS_FreeCString(js,t);JS_FreeValue(js,e);}
static J   conlog(JX*js,JC this,int n,JC*a){for(int i=0;i<n;i++){const char*s=Jstr(js,a[i]);if(!s)RE;if(i>0)fputc(' ',stdout);fputs(s,stdout);JS_FreeCString(js,s);}fputc('\n',stdout);return JU;}
static int regcon(JX*js){J g=JG(js);J con=JS_NewObject(js);JSP(js,con,"log",JS_NewCFunction(js,conlog,"log",1));int r=JSP(js,g,"console",con);JS_FreeValue(js,g);return r;}

static int jsfile(JX*js,const char*file){FILE *f=fopen(file,"rb");if(!f){perror(file);return -1;}
 if(fseek(f,0,SEEK_END)!=0){perror("fseek");fclose(f);return -1;}long n=ftell(f);if(n<0){perror("ftell");fclose(f);return -1;}if(fseek(f,0,SEEK_SET)!=0){perror("fseek");fclose(f);return -1;}
 size_t sz=(size_t)n;char *s=malloc(sz+1);if(!s){fprintf(stderr,"oom\n");fclose(f);return -1;}
 size_t m=fread(s,1,sz,f);fclose(f);if(m!=sz){fprintf(stderr,"cannot read %s\n",file);free(s);return -1;};s[sz]='\0';
 J r=JS_Eval(js,s,sz,file,JS_EVAL_TYPE_GLOBAL);free(s);if(JS_IsException(r)){printexception(js);return -1;};JS_FreeValue(js,r);return 0;}

int main(int n,char**a) {int ec=1;JSRuntime*rt=JS_NewRuntime();if(!rt){fprintf(stderr,"qjs\n");return 1;}
 JX*js=JS_NewContext(rt);if(!js){fprintf(stderr,"qjs context\n");JS_FreeRuntime(rt);return 1;}
 if(regcon(js)<0){fprintf(stderr,"reg console\n"); goto cleanup;};if(regctx(js)<0){fprintf(stderr,"reg ctx\n"); goto cleanup;}

 //cnvplot.js
 static const unsigned char cnvplot[]={
#embed "../cnvplot.js"
 ,0};
 J r=JS_Eval(js,(const char *)cnvplot,sizeof(cnvplot)-1,"cnvplot.js",JS_EVAL_TYPE_GLOBAL);
 if (JS_IsException(r)){printexception(js);goto cleanup; }
 JS_FreeValue(js,r);
    
 //fake cnv/ctx
 //fontBoundingBoxAscent+m.fontBoundingBoxDescent/width
 const char*s="globalThis.ctx=createCtx(800,600,new Uint32Array(800*600));\n"
  "globalThis.cnv=()=>({getContext:x=>ctx,width:ctx.width,height:ctx.height});\n";
 r=JS_Eval(js,s,strlen(s),"ctx.js",JS_EVAL_TYPE_GLOBAL);if(JS_IsException(r)){printexception(js); goto cleanup;};JS_FreeValue(js,r);

 //args
 for(int i=1;i<n;i++)jsfile(js,a[i]);

 J g=JG(js),o=JP(js,g,"ctx");if(JS_IsException(o)){JS_FreeValue(js,g);printexception(js); goto cleanup;}
 Ctx*ctx=JS_GetOpaque(o,ctxid);if(!ctx){fprintf(stderr,"cannot access ctx\n");JS_FreeValue(js,o);JS_FreeValue(js,g);goto cleanup;}
 cairo_surface_flush(CS);cairo_status_t st=cairo_surface_write_to_png(CS,"out.png");JS_FreeValue(js,o);JSP(js,g,"ctx",JU);
 JSP(js,g,"pixels",JU);JS_FreeValue(js,g);if(st!=CAIRO_STATUS_SUCCESS){fprintf(stderr, "png write: %s\n",cairo_status_to_string(st));goto cleanup;}
 printf("wrote out.png\n");ec=0;
cleanup:
 JS_FreeContext(js);JS_RunGC(rt);JS_FreeRuntime(rt);return ec;
}
