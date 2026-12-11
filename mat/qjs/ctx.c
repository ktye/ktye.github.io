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
#define JG JS_GetGlobalObject
#define JF JS_ToFloat64
#define JI JS_ToInt32
#define Jstr JS_ToCString
#define CS ctx->s
#define CR ctx->r
#define CB ctx->b

typedef struct{cairo_surface_t*s;cairo_t*r;J b;uint32_t *px;int w;int h;} Ctx;
static JSClassID ctxid;
static void ctx_final(JSRuntime*rt,J v){Ctx*ctx=JS_GetOpaque(v,ctxid);if(!ctx)return;if(CR)cairo_destroy(CR);if(CS)cairo_surface_destroy(CS);JS_FreeValueRT(rt,CB);free(ctx);}

static int parsecolor(JX*js,J value,double*r,double*g,double*b){const char*s=Jstr(js,value);if(!s)return -1;if(strlen(s)!=7||s[0]!='#'){JS_FreeCString(js,s);return -1;}
 char*e=NULL;unsigned long rgb=strtoul(s+1,&e,16);int ok=e==s+7&&*e=='\0';JS_FreeCString(js,s);if(!ok)return -1;
 *r=((rgb>>16)&255)/255.0;*g=((rgb>>8)&255)/255.0;*b=(rgb&255)/255.0;return 0;}
static J fillRect(JX*js,JC this,int n,JC*a){Ctx*ctx=JS_GetOpaque2(js,this,ctxid);if(!ctx)RE;if(n<4)return JS_ThrowTypeError(js,"fillRect");
 double x,y,w,h;if(JF(js,&x,a[0])<0||JF(js,&y,a[1])<0||JF(js,&w,a[2])<0||JF(js,&h,a[3])<0){RE;}
 J c=JS_GetPropertyStr(js,this,"fillStyle");if(JS_IsException(c))RE;
 double r,g,b;int ok=parsecolor(js,c,&r,&g,&b);JS_FreeValue(js,c);if(ok<0){return JS_ThrowTypeError(js,"fillStyle");}
 cairo_set_source_rgb(CR,r,g,b);cairo_rectangle(CR,x,y,w,h);cairo_fill(CR);cairo_surface_flush(CS);return JU;}

static const JSCFunctionListEntry funcs[] = {
    JS_CFUNC_DEF("fillRect", 4, fillRect),
};

static J createCtx(JX*js,JC this,int n,JC*a){int w,h;if(n<3)return JS_ThrowTypeError(js,"createCtx");if(JI(js,&w,a[0])<0||JI(js,&h,a[1])<0)RE;
 if(w<=0||h<=0){return JS_ThrowRangeError(js,"width,height>0");}
 J g=JG(js),u=JS_GetPropertyStr(js,g,"Uint32Array");JS_FreeValue(js,g);if(JS_IsException(u))RE;
 int iu=JS_IsInstanceOf(js,a[2],u);JS_FreeValue(js,u);if(iu<0)RE;if(!iu){return JS_ThrowTypeError(js, "pixels are not uint32s");}
 size_t off=0,sz=0,bs=0;J buf=JS_GetTypedArrayBuffer(js,a[2],&off,&sz,&bs);if(JS_IsException(buf))RE;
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
 JS_SetOpaque(o,ctx);
 JS_SetPropertyStr(js,o,"width",JS_NewInt32(js,w));
 JS_SetPropertyStr(js,o,"height",JS_NewInt32(js,h));
 JS_SetPropertyStr(js,o,"fillStyle",JS_NewString(js,"#000000"));
 JS_SetPropertyStr(js,o,"fontStyle",JS_NewString(js,"sans"));
 return o;}
static int regctx(JX*js){JSRuntime*rt=JS_GetRuntime(js);JS_NewClassID(&ctxid);
 JSClassDef class_def={.class_name="DrawContext",.finalizer=ctx_final};if(JS_NewClass(rt,ctxid,&class_def)<0)return -1;
 J p=JS_NewObject(js);if(JS_SetPropertyFunctionList(js,p,funcs,sizeof(funcs)/sizeof(funcs[0]))<0){JS_FreeValue(js,p);return -1;}
 JS_SetClassProto(js,ctxid,p);J g=JG(js);J f=JS_NewCFunction(js,createCtx,"createCtx",3);int rc=JS_SetPropertyStr(js,g,"createCtx",f);
 JS_FreeValue(js,g);return rc;}
static void printexception(JX*js){J e=JS_GetException(js);const char*s=Jstr(js,e);fprintf(stderr,"jserror: %s\n",s?s:"??");if(s)JS_FreeCString(js,s);JS_FreeValue(js,e);}

int main(void) {
    int exit_code = 1;
    JSRuntime *rt = JS_NewRuntime();
    if (!rt) { fprintf(stderr, "Could not create QuickJS runtime\n"); return 1; }
    JX*js = JS_NewContext(rt);
    if (!js) { fprintf(stderr, "Could not create QuickJS context\n"); JS_FreeRuntime(rt); return 1; }
    if (regctx(js) < 0) { fprintf(stderr, "Could not register drawing context\n"); goto cleanup; }

    const char *script =
        "globalThis.pixels = new Uint32Array(320 * 200);\n"
        "globalThis.ctx = createCtx(320, 200, pixels);\n"
        "ctx.fillStyle = '#00ff00';\n"
        "ctx.fillRect(40, 30, 180, 100);\n";

    J result = JS_Eval( js, script, strlen(script), "<drawing-example>", JS_EVAL_TYPE_GLOBAL); if (JS_IsException(result)) { printexception(js); goto cleanup; }
    JS_FreeValue(js, result);
    J g=JG(js);
    J ctx_obj = JS_GetPropertyStr(js, g, "ctx"); if (JS_IsException(ctx_obj)) { JS_FreeValue(js, g); printexception(js); goto cleanup; }
    Ctx*ctx = JS_GetOpaque(ctx_obj, ctxid); if (!ctx) { fprintf(stderr, "Could not access drawing context\n"); JS_FreeValue(js, ctx_obj); JS_FreeValue(js, g); goto cleanup; }
    cairo_surface_flush(CS);
    cairo_status_t status = cairo_surface_write_to_png(CS,"output.png");
    JS_FreeValue(js, ctx_obj);
    JS_SetPropertyStr(js, g, "ctx", JU);
    JS_SetPropertyStr(js, g, "pixels", JU);
    JS_FreeValue(js, g);
    if (status != CAIRO_STATUS_SUCCESS) { fprintf(stderr, "PNG write failed: %s\n", cairo_status_to_string(status)); goto cleanup; }
    printf("Wrote output.png\n"); exit_code = 0;
cleanup:
    JS_FreeContext(js);
    JS_RunGC(rt);
    JS_FreeRuntime(rt);
    return exit_code;
}
