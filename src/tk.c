/* Tk — Token Programming Language
 * Copyright (C) 2026 elvasi
 * Licensed under GPL-3.0; see LICENSE and NOTICE.
 */
/* Tk v0.2 bootstrap: lexer, parser, AST and small tree-walking interpreter.
 * Temporary bootstrap implementation in C11; Tk itself is the target language.
 */
#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <limits.h>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

typedef enum {
    TK_EOF, TK_IDENT, TK_INT, TK_FLOAT, TK_STRING,
    TK_HASH, TK_LPAREN, TK_RPAREN, TK_LBRACE, TK_RBRACE,
    TK_LBRACKET, TK_RBRACKET, TK_COMMA, TK_COLON, TK_SEMI,
    TK_DOT, TK_QUESTION, TK_PLUS, TK_MINUS, TK_STAR, TK_SLASH,
    TK_PERCENT, TK_ASSIGN, TK_EQ, TK_NE, TK_LT, TK_GT, TK_LE,
    TK_GE, TK_AND, TK_OR, TK_NOT, TK_BIT_AND, TK_BIT_OR,
    TK_BIT_XOR, TK_SHL, TK_SHR, TK_ARROW, TK_FATARROW, TK_ERROR
} TokenKind;
typedef struct { TokenKind kind; size_t start, length; unsigned line, col; } Token;
typedef struct { const char *src; size_t len, pos; unsigned line, col; bool failed; } Lexer;
static const char *names[] = {
    "EOF","IDENT","INT","FLOAT","STRING","HASH","LPAREN","RPAREN","LBRACE","RBRACE",
    "LBRACKET","RBRACKET","COMMA","COLON","SEMI","DOT","QUESTION","PLUS","MINUS","STAR",
    "SLASH","PERCENT","ASSIGN","EQ","NE","LT","GT","LE","GE","AND","OR","NOT","BIT_AND",
    "BIT_OR","BIT_XOR","SHL","SHR","ARROW","FATARROW","ERROR"
};
static char peek(Lexer *l){return l->pos<l->len?l->src[l->pos]:'\0';}
static char peek2(Lexer *l){return l->pos+1<l->len?l->src[l->pos+1]:'\0';}
static char advance(Lexer *l){char c=peek(l);if(c){l->pos++;if(c=='\n'){l->line++;l->col=1;}else l->col++;}return c;}
static bool match(Lexer *l,char c){if(peek(l)==c){advance(l);return true;}return false;}
static bool alpha_(char c){return(c>='a'&&c<='z')||(c>='A'&&c<='Z')||c=='_';}
static bool digit_(char c){return c>='0'&&c<='9';}
static Token make_token(Lexer*l,TokenKind k,size_t s,unsigned ln,unsigned col){Token t={k,s,l->pos-s,ln,col};return t;}
static void lex_error(Lexer*l,unsigned ln,unsigned col,const char*m){fprintf(stderr,"TK-L001: %u:%u: %s\n",ln,col,m);l->failed=true;}
static void skip_space(Lexer*l){for(;;){char c=peek(l);if(c==' '||c=='\t'||c=='\r'||c=='\n'){advance(l);continue;}if(c=='/'&&peek2(l)=='/'){while(peek(l)&&peek(l)!='\n')advance(l);continue;}if(c=='/'&&peek2(l)=='*'){unsigned ln=l->line,col=l->col;advance(l);advance(l);while(peek(l)&&!(peek(l)=='*'&&peek2(l)=='/'))advance(l);if(!peek(l))lex_error(l,ln,col,"unterminated block comment");else{advance(l);advance(l);}continue;}break;}}
static Token next_token(Lexer*l){skip_space(l);size_t s=l->pos;unsigned ln=l->line,col=l->col;char c=advance(l);if(!c)return make_token(l,TK_EOF,s,ln,col);
 if(alpha_(c)){while(alpha_(peek(l))||digit_(peek(l)))advance(l);return make_token(l,TK_IDENT,s,ln,col);}
 if(digit_(c)){while(digit_(peek(l)))advance(l);bool fl=false;if(peek(l)=='.'&&digit_(peek2(l))){fl=true;advance(l);while(digit_(peek(l)))advance(l);}if(peek(l)=='e'||peek(l)=='E'){size_t p=l->pos;unsigned cc=l->col;advance(l);if(peek(l)=='+'||peek(l)=='-')advance(l);if(digit_(peek(l))){fl=true;while(digit_(peek(l)))advance(l);}else{l->pos=p;l->col=cc;}}return make_token(l,fl?TK_FLOAT:TK_INT,s,ln,col);}
 if(c=='"'){while(peek(l)&&peek(l)!='"'){if(peek(l)=='\n'){lex_error(l,ln,col,"newline in string literal");return make_token(l,TK_ERROR,s,ln,col);}if(advance(l)=='\\'&&peek(l))advance(l);}if(!match(l,'"')){lex_error(l,ln,col,"unterminated string literal");return make_token(l,TK_ERROR,s,ln,col);}return make_token(l,TK_STRING,s,ln,col);}
#define ONE(ch,k) case ch:return make_token(l,k,s,ln,col)
 switch(c){ONE('#',TK_HASH);ONE('(',TK_LPAREN);ONE(')',TK_RPAREN);ONE('{',TK_LBRACE);ONE('}',TK_RBRACE);ONE('[',TK_LBRACKET);ONE(']',TK_RBRACKET);ONE(',',TK_COMMA);ONE(':',TK_COLON);ONE(';',TK_SEMI);ONE('.',TK_DOT);ONE('?',TK_QUESTION);ONE('+',TK_PLUS);ONE('*',TK_STAR);ONE('%',TK_PERCENT);
 case '-':return make_token(l,match(l,'>')?TK_ARROW:TK_MINUS,s,ln,col);
 case '=':if(match(l,'='))return make_token(l,TK_EQ,s,ln,col);if(match(l,'>'))return make_token(l,TK_FATARROW,s,ln,col);return make_token(l,TK_ASSIGN,s,ln,col);
 case '!':return make_token(l,match(l,'=')?TK_NE:TK_NOT,s,ln,col);
 case '<':if(match(l,'='))return make_token(l,TK_LE,s,ln,col);if(match(l,'<'))return make_token(l,TK_SHL,s,ln,col);return make_token(l,TK_LT,s,ln,col);
 case '>':if(match(l,'='))return make_token(l,TK_GE,s,ln,col);if(match(l,'>'))return make_token(l,TK_SHR,s,ln,col);return make_token(l,TK_GT,s,ln,col);
 case '&':return make_token(l,match(l,'&')?TK_AND:TK_BIT_AND,s,ln,col);case '|':return make_token(l,match(l,'|')?TK_OR:TK_BIT_OR,s,ln,col);case '^':return make_token(l,TK_BIT_XOR,s,ln,col);case '/':return make_token(l,TK_SLASH,s,ln,col);
 default:lex_error(l,ln,col,"unexpected character");return make_token(l,TK_ERROR,s,ln,col);}
#undef ONE
}
typedef struct {Token *v;size_t n,cap;} Tokens;
static void push_token(Tokens*t,Token x){if(t->n==t->cap){t->cap=t->cap?t->cap*2:128;t->v=realloc(t->v,t->cap*sizeof(Token));if(!t->v){fprintf(stderr,"out of memory\n");exit(2);}}t->v[t->n++]=x;}
static char *read_file(const char*path,size_t*length){FILE*f=fopen(path,"rb");if(!f)return NULL;if(fseek(f,0,SEEK_END)){fclose(f);return NULL;}long n=ftell(f);if(n<0){fclose(f);return NULL;}rewind(f);char*b=malloc((size_t)n+1);if(!b){fclose(f);return NULL;}size_t got=fread(b,1,(size_t)n,f);fclose(f);if(got!=(size_t)n){free(b);return NULL;}b[got]=0;*length=got;return b;}
static bool lex_all(const char*src,size_t len,Tokens*out){Lexer l={src,len,0,1,1,false};for(;;){Token t=next_token(&l);push_token(out,t);if(t.kind==TK_EOF)break;}return !l.failed;}

typedef enum {EX_INT,EX_FLOAT,EX_STRING,EX_BOOL,EX_VAR,EX_UNARY,EX_BINARY,EX_CALL} ExprKind;
typedef struct Expr Expr;typedef struct Stmt Stmt;typedef struct Function Function;
struct Expr{ExprKind kind;Token tok;char op[4];long long i;double f;char*s;Expr*a,*b;Expr**args;size_t argc;};
typedef enum {ST_BLOCK,ST_VAR,ST_ASSIGN,ST_EXPR,ST_IF,ST_WHILE,ST_RETURN} StmtKind;
struct Stmt{StmtKind kind;Token tok;char*name;char*type;bool mut;Expr*expr;Expr*condition;Stmt*then_branch,*else_branch;Stmt**items;size_t count;};
struct Function{char*name;char**params;char**types;size_t param_count;char*return_type;Stmt*body;Function*next;};
typedef struct{const char*src;Tokens*t;size_t p;bool failed;} Parser;
static Token*cur(Parser*p){return&p->t->v[p->p];}static Token*prev(Parser*p){return&p->t->v[p->p-1];}static bool is(Parser*p,TokenKind k){return cur(p)->kind==k;}static bool word(Parser*p,const char*w){Token*t=cur(p);return t->kind==TK_IDENT&&t->length==strlen(w)&&!memcmp(p->src+t->start,w,t->length);}static bool accept(Parser*p,TokenKind k){if(is(p,k)){p->p++;return true;}return false;}static bool accept_word(Parser*p,const char*w){if(word(p,w)){p->p++;return true;}return false;}

/* Tk v0.7 canonical keyword registry. The registry is language metadata;
 * only entries marked active have parser/runtime semantics in this release.
 * Reserved entries cannot be used as identifiers, protecting future syntax. */
typedef struct { const char *word, *area, *meaning; bool active; } TkKeyword;
static const TkKeyword tk_keywords[] = {
 {"fn","core","Declare a function",true}, {"let","core","Declare an immutable local",true},
 {"var","core","Declare a mutable local",true}, {"if","control","Conditional branch",true},
 {"else","control","Alternative branch",true}, {"while","control","Condition-controlled loop",true},
 {"return","control","Return from a function",true}, {"use","modules","Declare a module import; loading is not implemented",true},
 {"true","values","Boolean true literal",true}, {"false","values","Boolean false literal",true},
 {"for","control","Counted or iterator loop",false}, {"in","control","Membership and iteration clause",false},
 {"break","control","Exit the nearest loop",false}, {"continue","control","Continue the nearest loop",false},
 {"match","control","Pattern matching expression",false}, {"case","control","Pattern matching arm",false},
 {"default","control","Fallback match arm",false}, {"when","control","Guard condition",false},
 {"loop","control","Infinite loop",false}, {"until","control","Loop termination condition",false},
 {"then","control","Conditional expression separator",false}, {"yield","control","Yield a value from a generator",false},
 {"defer","control","Run cleanup when leaving scope",false}, {"try","errors","Propagate a recoverable error",false},
 {"catch","errors","Handle a recoverable error",false}, {"finally","errors","Run cleanup after error handling",false},
 {"throw","errors","Raise an error",false}, {"panic","errors","Terminate with a panic",false},
 {"recover","errors","Recover from a panic where permitted",false}, {"outcome","types","Result type constructor",false},
 {"option","types","Optional value type constructor",false}, {"some","types","Present optional value",false},
 {"none","types","Absent optional value",false}, {"success","types","Successful result value",false},
 {"err","types","Failed result value",false}, {"struct","types","Declare a structure",false},
 {"enum","types","Declare an enumeration",false}, {"union","types","Declare a tagged or untagged union",false},
 {"type","types","Declare a type alias",false}, {"trait","types","Declare a behavior interface",false},
 {"impl","types","Implement a trait or type methods",false}, {"where","types","Constrain generic parameters",false},
 {"self","types","Current receiver value",false},
 {"Self","types","Current implementing type",false}, {"mut","memory","Mutable reference or binding modifier",false},
 {"const","memory","Compile-time immutable value",false}, {"static","memory","Static storage duration",false},
 {"ref","memory","Borrowed reference",false}, {"move","memory","Transfer ownership",false},
 {"copy","memory","Explicit value copy",false},
 {"shared","memory","Shared ownership qualifier",false},
 {"alloc","memory","Explicit allocation operation",false},
 {"free","memory","Explicit deallocation operation",false}, {"arena","memory","Arena allocation region",false},
 {"stack","memory","Stack storage qualifier",false}, {"heap","memory","Heap storage qualifier",false},
 {"unsafe","safety","Explicit unsafe operation region",false}, {"safe","safety","Require safe operations",false},
 {"volatile","hardware","Volatile memory access",false}, {"atomic","concurrency","Atomic memory operation",false},
 {"thread","concurrency","Create or declare a thread",false}, {"async","concurrency","Asynchronous function or block",false},
 {"await","concurrency","Await asynchronous completion",false}, {"spawn","concurrency","Start concurrent work",false},
 {"parallel","concurrency","Parallel execution region",false}, {"mutex","concurrency","Mutual exclusion primitive",false},
 {"lock","concurrency","Acquire a lock",false}, {"unlock","concurrency","Release a lock",false},
 {"channel","concurrency","Typed communication channel",false}, {"select","concurrency","Select among concurrent operations",false},
 {"module","modules","Declare a module",false}, {"import","modules","Import a module or symbol",false},
 {"export","modules","Export a public symbol",false}, {"package","modules","Declare package metadata",false},
 {"public","visibility","Public visibility",false}, {"private","visibility","Private visibility",false},
 {"protected","visibility","Restricted visibility",false}, {"internal","visibility","Module visibility",false},
 {"extern","interop","Declare an external ABI symbol",false}, {"link","interop","Declare a link dependency",false},
 {"abi","interop","Select an application binary interface",false}, {"inline","optimization","Request function inlining",false},
 {"noinline","optimization","Prevent function inlining",false}, {"comptime","optimization","Evaluate during compilation",false},
 {"compile","optimization","Compile-time execution directive",false}, {"runtime","optimization","Runtime evaluation context",false},
 {"vector","numeric","Vector value or operation",false}, {"simd","numeric","SIMD operation region",false},
 {"gpu","hardware","GPU execution or resource declaration",false}, {"kernel","hardware","GPU or OS kernel declaration",false},
 {"device","hardware","Device-side code or resource",false}, {"target","build","Compilation target selection",false},
 {"feature","build","Conditional compilation feature",false}, {"debug","build","Debug configuration directive",false},
 {"release","build","Release configuration directive",false}, {"test","tooling","Test declaration or test mode",false},
 {"bench","tooling","Benchmark declaration or benchmark mode",false}, {"reflect","metaprogramming","Compile-time reflection operation",false},
 {"macro","metaprogramming","Macro declaration",false}, {"asm","hardware","Inline assembly block",false}
};
#define TK_KEYWORD_COUNT (sizeof(tk_keywords)/sizeof(tk_keywords[0]))
static const TkKeyword *tk_find_keyword(const char *s,size_t n){
 for(size_t i=0;i<TK_KEYWORD_COUNT;i++)if(strlen(tk_keywords[i].word)==n&&!memcmp(tk_keywords[i].word,s,n))return &tk_keywords[i];
 return NULL;
}
static bool tk_is_reserved_token(Parser *p,Token t){return t.kind==TK_IDENT&&tk_find_keyword(p->src+t.start,t.length)!=NULL;}
static int command_keywords(void){printf("Tk v0.7 keyword registry: %zu entries\n",(size_t)TK_KEYWORD_COUNT);for(size_t i=0;i<TK_KEYWORD_COUNT;i++)printf("%-10s %-16s %s [%s]\n",tk_keywords[i].word,tk_keywords[i].area,tk_keywords[i].meaning,tk_keywords[i].active?"active":"reserved");return 0;}
static int command_keyword(const char *w){const TkKeyword*k=tk_find_keyword(w,strlen(w));if(!k){printf("'%s' is not a Tk reserved keyword.\n",w);return 1;}printf("%s\nCategory: %s\nStatus: %s\nMeaning: %s\n",k->word,k->area,k->active?"active in v0.7":"reserved for future language features",k->meaning);return 0;}

static void parse_error(Parser*p,const char*m){Token*t=cur(p);fprintf(stderr,"TK-P001: %u:%u: %s (near '%.*s')\n",t->line,t->col,m,(int)t->length,p->src+t->start);p->failed=true;}
static bool expect(Parser*p,TokenKind k,const char*m){if(k==TK_IDENT&&is(p,TK_IDENT)&&tk_is_reserved_token(p,*cur(p))){parse_error(p,"reserved keyword cannot be used as an identifier");return false;}if(accept(p,k))return true;parse_error(p,m);return false;}
static char*tok_text(Parser*p,Token t){char*s=malloc(t.length+1);memcpy(s,p->src+t.start,t.length);s[t.length]=0;return s;}
static Expr*new_expr(ExprKind k,Token t){Expr*e=calloc(1,sizeof(*e));if(!e)exit(2);e->kind=k;e->tok=t;return e;}
static Stmt*new_stmt(StmtKind k,Token t){Stmt*s=calloc(1,sizeof(*s));if(!s)exit(2);s->kind=k;s->tok=t;return s;}
static int precedence(TokenKind k){switch(k){case TK_OR:return 1;case TK_AND:return 2;case TK_EQ:case TK_NE:return 3;case TK_LT:case TK_LE:case TK_GT:case TK_GE:return 4;case TK_PLUS:case TK_MINUS:return 5;case TK_STAR:case TK_SLASH:case TK_PERCENT:return 6;default:return 0;}}
static Expr*parse_expr(Parser*p,int minp);
static Expr*parse_primary(Parser*p){Token t=*cur(p);if(accept(p,TK_INT)){Expr*e=new_expr(EX_INT,t);e->i=strtoll(p->src+t.start,NULL,10);return e;}if(accept(p,TK_FLOAT)){Expr*e=new_expr(EX_FLOAT,t);e->f=strtod(p->src+t.start,NULL);return e;}if(accept(p,TK_STRING)){Expr*e=new_expr(EX_STRING,t);size_t n=t.length>=2?t.length-2:0;e->s=calloc(n+1,1);size_t j=0;for(size_t i=0;i<n;i++){char c=p->src[t.start+1+i];if(c=='\\'&&i+1<n){char q=p->src[t.start+1+(++i)];switch(q){case 'n':c='\n';break;case 't':c='\t';break;case 'r':c='\r';break;default:c=q;}}e->s[j++]=c;}e->s[j]=0;return e;}if(accept_word(p,"true")||accept_word(p,"false")){Expr*e=new_expr(EX_BOOL,t);e->i=(t.length==4);return e;}if(tk_is_reserved_token(p,t)){parse_error(p,"reserved keyword is not valid in this expression position");return new_expr(EX_INT,t);}if(accept(p,TK_IDENT)){Expr*e=new_expr(EX_VAR,t);e->s=tok_text(p,t);while(accept(p,TK_DOT)){if(!expect(p,TK_IDENT,"expected name after dot"))break;char*part=tok_text(p,*prev(p));size_t n=strlen(e->s)+strlen(part)+2;char*joined=malloc(n);snprintf(joined,n,"%s.%s",e->s,part);e->s=joined;}if(accept(p,TK_LPAREN)){e->kind=EX_CALL;e->args=NULL;e->argc=0;if(!is(p,TK_RPAREN)){do{e->args=realloc(e->args,(e->argc+1)*sizeof(Expr*));e->args[e->argc++]=parse_expr(p,1);}while(accept(p,TK_COMMA));}expect(p,TK_RPAREN,"expected ')' after arguments");}return e;}if(accept(p,TK_LPAREN)){Expr*e=parse_expr(p,1);expect(p,TK_RPAREN,"expected ')' after expression");return e;}if(is(p,TK_MINUS)||is(p,TK_NOT)){p->p++;Expr*e=new_expr(EX_UNARY,t);strncpy(e->op,t.kind==TK_MINUS?"-":"!",3);e->a=parse_expr(p,7);return e;}parse_error(p,"expected expression");return new_expr(EX_INT,t);}
static Expr*parse_expr(Parser*p,int minp){Expr*left=parse_primary(p);for(;;){Token op=*cur(p);int prec=precedence(op.kind);if(prec<minp||prec==0)break;p->p++;Expr*right=parse_expr(p,prec+1);Expr*e=new_expr(EX_BINARY,op);e->a=left;e->b=right;strncpy(e->op,names[op.kind],3);left=e;}return left;}
static Stmt*parse_statement(Parser*p);
static Stmt*parse_block(Parser*p){Token t=*cur(p);expect(p,TK_LBRACE,"expected '{'");Stmt*b=new_stmt(ST_BLOCK,t);while(!is(p,TK_RBRACE)&&!is(p,TK_EOF)&&!p->failed){if(accept(p,TK_SEMI))continue;Stmt*s=parse_statement(p);if(s){b->items=realloc(b->items,(b->count+1)*sizeof(Stmt*));b->items[b->count++]=s;}else break;}expect(p,TK_RBRACE,"expected '}'");return b;}
static Stmt*parse_statement(Parser*p){Token t=*cur(p);if(is(p,TK_LBRACE))return parse_block(p);if(accept_word(p,"let")||accept_word(p,"var")){bool mut=(p->src[t.start]=='v');Stmt*s=new_stmt(ST_VAR,t);s->mut=mut;if(!expect(p,TK_IDENT,"expected variable name"))return s;s->name=tok_text(p,*prev(p));if(accept(p,TK_COLON)){if(!expect(p,TK_IDENT,"expected type name"))return s;s->type=tok_text(p,*prev(p));}expect(p,TK_ASSIGN,"expected '=' in variable declaration");s->expr=parse_expr(p,1);accept(p,TK_SEMI);return s;}
 if(accept_word(p,"if")){Stmt*s=new_stmt(ST_IF,t);s->condition=parse_expr(p,1);s->then_branch=parse_block(p);if(accept_word(p,"else")){if(word(p,"if"))s->else_branch=parse_statement(p);else s->else_branch=parse_block(p);}return s;}
 if(accept_word(p,"while")){Stmt*s=new_stmt(ST_WHILE,t);s->condition=parse_expr(p,1);s->then_branch=parse_block(p);return s;}
 if(accept_word(p,"return")){Stmt*s=new_stmt(ST_RETURN,t);if(!is(p,TK_RBRACE)&&!is(p,TK_EOF)&&!is(p,TK_SEMI))s->expr=parse_expr(p,1);accept(p,TK_SEMI);return s;}
 if(is(p,TK_IDENT)&&p->p+1<p->t->n&&p->t->v[p->p+1].kind==TK_ASSIGN){Stmt*s=new_stmt(ST_ASSIGN,t);s->name=tok_text(p,t);p->p+=2;s->expr=parse_expr(p,1);accept(p,TK_SEMI);return s;}
 Stmt*s=new_stmt(ST_EXPR,t);s->expr=parse_expr(p,1);accept(p,TK_SEMI);return s;}
static Function*parse_program(Parser*p){Function*head=NULL,**tail=&head;while(!is(p,TK_EOF)&&!p->failed){if(accept(p,TK_HASH)){unsigned ln=prev(p)->line;while(!is(p,TK_EOF)&&cur(p)->line==ln)p->p++;continue;}if(accept_word(p,"use")){while(!is(p,TK_EOF)&&!is(p,TK_SEMI)&&cur(p)->line==prev(p)->line)p->p++;accept(p,TK_SEMI);continue;}Token t=*cur(p);if(!accept_word(p,"fn")){parse_error(p,"expected function declaration (fn name)");break;}if(!expect(p,TK_IDENT,"expected function name"))break;Function*f=calloc(1,sizeof(*f));f->name=tok_text(p,*prev(p));expect(p,TK_LPAREN,"expected '(' after function name");if(!is(p,TK_RPAREN)){do{if(!expect(p,TK_IDENT,"expected parameter name"))break;f->params=realloc(f->params,(f->param_count+1)*sizeof(char*));f->types=realloc(f->types,(f->param_count+1)*sizeof(char*));f->params[f->param_count]=tok_text(p,*prev(p));f->types[f->param_count]=NULL;if(accept(p,TK_COLON)){if(!expect(p,TK_IDENT,"expected parameter type"))break;f->types[f->param_count]=tok_text(p,*prev(p));}f->param_count++;}while(accept(p,TK_COMMA));}expect(p,TK_RPAREN,"expected ')' after parameters");if(accept(p,TK_ARROW)){if(!expect(p,TK_IDENT,"expected return type"))break;f->return_type=tok_text(p,*prev(p));}f->body=parse_block(p);*tail=f;tail=&f->next;(void)t;}return head;}

typedef enum{V_INT,V_FLOAT,V_STRING,V_BOOL,V_VOID} ValueKind;typedef struct{ValueKind kind;long long i;double f;char*s;}Value;
typedef struct Var{char*name;Value value;bool mut;struct Var*next;}Var;
typedef struct Env{Var*vars;struct Env*parent;}Env;
typedef struct{bool returned;Value value;bool failed;}Exec;
static char *copy_string(const char *s){size_t n=strlen(s?s:" ");char *p=malloc(n+1);if(!p)exit(2);memcpy(p,s?s:"",n+1);return p;}
static Value vint(long long x){Value v={V_INT,x,0,NULL};return v;}static Value vfloat(double x){Value v={V_FLOAT,0,x,NULL};return v;}static Value vbool(bool x){Value v={V_BOOL,x?1:0,0,NULL};return v;}static Value vstr(const char*s){Value v={V_STRING,0,0,copy_string(s?s:"")};return v;}static Value vvoid(void){Value v={0};v.kind=V_VOID;return v;}
static bool runtime_failed=false;

#ifdef _WIN32
#define CALC_DISPLAY_ID 100
#define CALC_FIRST_BUTTON 200
static HWND calc_display;
static char calc_text[128]="0";
static double calc_left=0.0;
static char calc_operator=0;
static bool calc_new_entry=true;
static void calc_set_text(void){SetWindowTextA(calc_display,calc_text);}
static double calc_read(void){return strtod(calc_text,NULL);}
static void calc_format(double x){snprintf(calc_text,sizeof(calc_text),"%.12g",x);calc_new_entry=true;calc_set_text();}
static void calc_press(int id){
    if(id>=CALC_FIRST_BUTTON&&id<CALC_FIRST_BUTTON+10){char d=(char)('0'+(id-CALC_FIRST_BUTTON));size_t n=strlen(calc_text);if(calc_new_entry||!strcmp(calc_text,"0")){calc_text[0]=d;calc_text[1]=0;calc_new_entry=false;}else if(n+1<sizeof(calc_text)){calc_text[n]=d;calc_text[n+1]=0;}calc_set_text();return;}
    if(id==220){if(calc_new_entry){strcpy(calc_text,"0.");calc_new_entry=false;}else if(!strchr(calc_text,'.')&&strlen(calc_text)+1<sizeof(calc_text))strcat(calc_text,".");calc_set_text();return;}
    if(id==221){strcpy(calc_text,"0");calc_left=0;calc_operator=0;calc_new_entry=true;calc_set_text();return;}
    if(id>=222&&id<=225){calc_left=calc_read();calc_operator=(id==222?'+':id==223?'-':id==224?'*':'/');calc_new_entry=true;return;}
    if(id==226&&calc_operator){double right=calc_read(),result=calc_left;if(calc_operator=='+')result+=right;else if(calc_operator=='-')result-=right;else if(calc_operator=='*')result*=right;else if(calc_operator=='/') {if(right==0.0){strcpy(calc_text,"Cannot divide by zero");calc_operator=0;calc_new_entry=true;calc_set_text();return;}result/=right;}calc_operator=0;calc_format(result);return;}
    if(id==227){size_t n=strlen(calc_text);if(n>1)calc_text[n-1]=0;else strcpy(calc_text,"0");calc_new_entry=false;calc_set_text();}
}
static LRESULT CALLBACK calc_wndproc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp){
    (void)lp;
    if(msg==WM_CREATE){
        calc_display=CreateWindowExA(WS_EX_CLIENTEDGE,"EDIT","0",WS_CHILD|WS_VISIBLE|ES_RIGHT|ES_READONLY,12,12,256,42,hwnd,(HMENU)(INT_PTR)CALC_DISPLAY_ID,GetModuleHandleA(NULL),NULL);
        const char*labels[20]={"7","8","9","/","4","5","6","*","1","2","3","-","0",".","=","+","C","Back"};
        const int ids[20]={CALC_FIRST_BUTTON+7,CALC_FIRST_BUTTON+8,CALC_FIRST_BUTTON+9,225,CALC_FIRST_BUTTON+4,CALC_FIRST_BUTTON+5,CALC_FIRST_BUTTON+6,224,CALC_FIRST_BUTTON+1,CALC_FIRST_BUTTON+2,CALC_FIRST_BUTTON+3,223,CALC_FIRST_BUTTON,CALC_FIRST_BUTTON+0+20,226,222,221,227};
        for(int i=0;i<18;i++){int col=i%4,row=i/4;CreateWindowExA(0,"BUTTON",labels[i],WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON,12+col*64,66+row*54,58,46,hwnd,(HMENU)(INT_PTR)ids[i],GetModuleHandleA(NULL),NULL);}
        return 0;
    }
    if(msg==WM_COMMAND){int id=LOWORD(wp);if(id>=CALC_FIRST_BUTTON&&id<=227){calc_press(id);return 0;}}
    if(msg==WM_DESTROY){PostQuitMessage(0);return 0;}
    return DefWindowProcA(hwnd,msg,wp,lp);
}
static bool gui_calculator(void){
    const char*cls="TkNativeCalculatorWindow";WNDCLASSA wc;memset(&wc,0,sizeof(wc));wc.lpfnWndProc=calc_wndproc;wc.hInstance=GetModuleHandleA(NULL);wc.lpszClassName=cls;wc.hCursor=LoadCursor(NULL,IDC_ARROW);wc.hbrBackground=(HBRUSH)(COLOR_WINDOW+1);
    if(!RegisterClassA(&wc)&&GetLastError()!=ERROR_CLASS_ALREADY_EXISTS){fprintf(stderr,"TK-G001: cannot register calculator window class\n");return false;}
    HWND hwnd=CreateWindowExA(0,cls,"Tk Calculator",WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX,CW_USEDEFAULT,CW_USEDEFAULT,292,370,NULL,NULL,wc.hInstance,NULL);
    if(!hwnd){fprintf(stderr,"TK-G001: cannot create calculator window\n");return false;}
    ShowWindow(hwnd,SW_SHOW);UpdateWindow(hwnd);MSG msg;while(GetMessageA(&msg,NULL,0,0)>0){TranslateMessage(&msg);DispatchMessageA(&msg);}return true;
}
#else
static bool gui_calculator(void){fprintf(stderr,"TK-G001: gui.calculator() is currently supported on Windows only\n");return false;}
#endif
static void runtime_error(Token t,const char*m){fprintf(stderr,"TK-R001: %u:%u: %s\n",t.line,t.col,m);runtime_failed=true;}
static Var*find_var(Env*e,const char*n){for(Env*x=e;x;x=x->parent)for(Var*v=x->vars;v;v=v->next)if(!strcmp(v->name,n))return v;return NULL;}
static bool truth(Value v){if(v.kind==V_BOOL||v.kind==V_INT)return v.i!=0;if(v.kind==V_FLOAT)return v.f!=0;if(v.kind==V_STRING)return v.s&&v.s[0];return false;}
static double number(Value v){return v.kind==V_FLOAT?v.f:(double)v.i;}
static void print_value(Value v){switch(v.kind){case V_INT:printf("%lld",v.i);break;case V_FLOAT:printf("%.15g",v.f);break;case V_STRING:printf("%s",v.s?v.s:"");break;case V_BOOL:printf(v.i?"true":"false");break;case V_VOID:break;}}
static Function*functions;
static Value eval(Expr*e,Env*env,int depth);
static Exec exec_stmt(Stmt*s,Env*env,int depth);
static Value call_function(const char*name,Value*args,size_t argc,Token at,int depth){if(!strcmp(name,"out")||!strcmp(name,"print")){for(size_t i=0;i<argc;i++){if(i)putchar(' ');print_value(args[i]);}putchar('\n');return vvoid();}if(!strcmp(name,"gui.calculator")){if(argc){fprintf(stderr,"TK-G001: gui.calculator() takes no arguments\n");runtime_failed=true;}else if(!gui_calculator())runtime_failed=true;return vvoid();}Function*f=functions;while(f&&strcmp(f->name,name))f=f->next;if(!f){runtime_error(at,"unknown function");return vvoid();}if(depth>128){runtime_error(at,"maximum call depth exceeded");return vvoid();}if(argc!=f->param_count){runtime_error(at,"wrong number of function arguments");return vvoid();}Env local={0};for(size_t i=0;i<argc;i++){Var*v=calloc(1,sizeof(*v));v->name=f->params[i];v->value=args[i];v->mut=false;v->next=local.vars;local.vars=v;}Exec r=exec_stmt(f->body,&local,depth+1);return r.returned?r.value:vvoid();}
static Value eval(Expr*e,Env*env,int depth){if(!e)return vvoid();switch(e->kind){case EX_INT:return vint(e->i);case EX_FLOAT:return vfloat(e->f);case EX_STRING:return vstr(e->s);case EX_BOOL:return vbool(e->i!=0);case EX_VAR:{Var*v=find_var(env,e->s);if(!v){runtime_error(e->tok,"unknown variable");return vvoid();}return v->value;}case EX_CALL:{Value*args=calloc(e->argc?e->argc:1,sizeof(Value));for(size_t i=0;i<e->argc;i++)args[i]=eval(e->args[i],env,depth);Value r=call_function(e->s,args,e->argc,e->tok,depth);free(args);return r;}case EX_UNARY:{Value a=eval(e->a,env,depth);if(!strcmp(e->op,"-"))return a.kind==V_FLOAT?vfloat(-a.f):vint(-a.i);return vbool(!truth(a));}case EX_BINARY:{Value a=eval(e->a,env,depth);TokenKind k=e->tok.kind;if(k==TK_AND&&!truth(a))return vbool(false);if(k==TK_OR&&truth(a))return vbool(true);Value b=eval(e->b,env,depth);if(k==TK_PLUS&&a.kind==V_STRING&&b.kind==V_STRING){size_t n=strlen(a.s)+strlen(b.s)+1;char*z=malloc(n);snprintf(z,n,"%s%s",a.s,b.s);Value r=vstr(z);free(z);return r;}if(k==TK_EQ||k==TK_NE){bool eq;if(a.kind==V_STRING&&b.kind==V_STRING)eq=!strcmp(a.s,b.s);else if(a.kind==V_FLOAT||b.kind==V_FLOAT)eq=number(a)==number(b);else eq=a.kind==b.kind&&a.i==b.i;return vbool(k==TK_EQ?eq:!eq);}if(k==TK_AND)return vbool(truth(a)&&truth(b));if(k==TK_OR)return vbool(truth(a)||truth(b));if(k==TK_LT||k==TK_LE||k==TK_GT||k==TK_GE){bool r;if(a.kind==V_FLOAT||b.kind==V_FLOAT){double x=number(a),y=number(b);r=k==TK_LT?x<y:k==TK_LE?x<=y:k==TK_GT?x>y:x>=y;}else{long long x=a.i,y=b.i;r=k==TK_LT?x<y:k==TK_LE?x<=y:k==TK_GT?x>y:x>=y;}return vbool(r);}if(a.kind==V_FLOAT||b.kind==V_FLOAT){double x=number(a),y=number(b);switch(k){case TK_PLUS:return vfloat(x+y);case TK_MINUS:return vfloat(x-y);case TK_STAR:return vfloat(x*y);case TK_SLASH:if(y==0){runtime_error(e->tok,"division by zero");return vvoid();}return vfloat(x/y);default:break;}}else{long long x=a.i,y=b.i;switch(k){case TK_PLUS:return vint(x+y);case TK_MINUS:return vint(x-y);case TK_STAR:return vint(x*y);case TK_SLASH:if(!y){runtime_error(e->tok,"division by zero");return vvoid();}if(x==LLONG_MIN&&y==-1){runtime_error(e->tok,"integer overflow");return vvoid();}return vint(x/y);case TK_PERCENT:if(!y){runtime_error(e->tok,"remainder by zero");return vvoid();}if(x==LLONG_MIN&&y==-1){runtime_error(e->tok,"integer overflow");return vvoid();}return vint(x%y);default:break;}}runtime_error(e->tok,"unsupported operation");return vvoid();}}return vvoid();}
static Exec exec_stmt(Stmt*s,Env*env,int depth){Exec ok={false,{0},false};if(!s)return ok;switch(s->kind){case ST_BLOCK:{Env local={0};local.parent=env;for(size_t i=0;i<s->count;i++){Exec r=exec_stmt(s->items[i],&local,depth);if(r.returned||r.failed)return r;}return ok;}case ST_VAR:{if(find_var((Env*)&(Env){.vars=env->vars,.parent=NULL},s->name)){runtime_error(s->tok,"duplicate variable in current scope");ok.failed=true;return ok;}Value v=eval(s->expr,env,depth);Var*x=calloc(1,sizeof(*x));x->name=s->name;x->value=v;x->mut=s->mut;x->next=env->vars;env->vars=x;return ok;}case ST_ASSIGN:{Var*v=find_var(env,s->name);if(!v){runtime_error(s->tok,"assignment to unknown variable");ok.failed=true;return ok;}if(!v->mut){runtime_error(s->tok,"cannot assign to immutable variable");ok.failed=true;return ok;}v->value=eval(s->expr,env,depth);return ok;}case ST_EXPR:(void)eval(s->expr,env,depth);return ok;case ST_IF:if(truth(eval(s->condition,env,depth)))return exec_stmt(s->then_branch,env,depth);else return exec_stmt(s->else_branch,env,depth);case ST_WHILE:while(truth(eval(s->condition,env,depth))){Exec r=exec_stmt(s->then_branch,env,depth);if(r.returned||r.failed)return r;if(runtime_failed){ok.failed=true;return ok;}}return ok;case ST_RETURN:ok.returned=true;ok.value=s->expr?eval(s->expr,env,depth):vvoid();return ok;}return ok;}

/* v0.3 semantic analysis: conservative static type checker. */
typedef struct TBind { const char *name,*type; bool mut; struct TBind *next; } TBind;
typedef struct TScope { TBind *vars; struct TScope *parent; } TScope;
static bool type_errors=false;
static bool numeric_type(const char*t){return t&&(!strcmp(t,"int")||!strcmp(t,"i8")||!strcmp(t,"i16")||!strcmp(t,"i32")||!strcmp(t,"i64")||!strcmp(t,"u8")||!strcmp(t,"u16")||!strcmp(t,"u32")||!strcmp(t,"u64")||!strcmp(t,"f32")||!strcmp(t,"f64")||!strcmp(t,"float"));}
static const char *canon_type(const char*t){if(!t)return "unknown";if(!strcmp(t,"int")||!strcmp(t,"i8")||!strcmp(t,"i16")||!strcmp(t,"i32")||!strcmp(t,"i64")||!strcmp(t,"u8")||!strcmp(t,"u16")||!strcmp(t,"u32")||!strcmp(t,"u64"))return "int";if(!strcmp(t,"float")||!strcmp(t,"f32")||!strcmp(t,"f64"))return "float";if(!strcmp(t,"string")||!strcmp(t,"str"))return "str";if(!strcmp(t,"bool"))return "bool";if(!strcmp(t,"void"))return "void";return t;}
static void type_error(Token t,const char*msg,const char*expected,const char*got){fprintf(stderr,"TK-T001: %u:%u: %s (expected %s, got %s)\n",t.line,t.col,msg,expected?expected:"valid type",got?got:"unknown");type_errors=true;}
static TBind *type_find(TScope*s,const char*n){for(;s;s=s->parent)for(TBind*b=s->vars;b;b=b->next)if(!strcmp(b->name,n))return b;return NULL;}
static void type_add(TScope*s,const char*n,const char*t,bool mut){TBind*b=calloc(1,sizeof(*b));b->name=n;b->type=t;b->mut=mut;b->next=s->vars;s->vars=b;}
static const char *type_expr(Expr*e,TScope*scope);
static Function *find_function(const char*n){for(Function*f=functions;f;f=f->next)if(!strcmp(f->name,n))return f;return NULL;}
static const char *type_expr(Expr*e,TScope*scope){if(!e)return "void";switch(e->kind){case EX_INT:return "int";case EX_FLOAT:return "float";case EX_STRING:return "str";case EX_BOOL:return "bool";case EX_VAR:{TBind*b=type_find(scope,e->s);if(!b){type_error(e->tok,"unknown variable", "declared variable",e->s);return "unknown";}return canon_type(b->type);}case EX_CALL:{if(!strcmp(e->s,"out")||!strcmp(e->s,"print")){for(size_t i=0;i<e->argc;i++)type_expr(e->args[i],scope);return "void";}if(!strcmp(e->s,"gui.calculator")){if(e->argc)type_error(e->tok,"gui.calculator takes no arguments","0 arguments","arguments provided");return "void";}Function*f=find_function(e->s);if(!f){type_error(e->tok,"unknown function","declared function",e->s);return "unknown";}if(e->argc!=f->param_count){type_error(e->tok,"wrong number of arguments","matching argument count","different argument count");}size_t n=e->argc<f->param_count?e->argc:f->param_count;for(size_t i=0;i<n;i++){const char*a=type_expr(e->args[i],scope);const char*p=canon_type(f->types[i]);if(f->types[i]&&strcmp(p,"unknown")&&strcmp(a,"unknown")&&strcmp(a,p))type_error(e->args[i]->tok,"argument type mismatch",p,a);}return canon_type(f->return_type?f->return_type:"void");}case EX_UNARY:{const char*a=type_expr(e->a,scope);if(!strcmp(e->op,"!")){if(strcmp(a,"bool")&&strcmp(a,"unknown"))type_error(e->tok,"logical NOT requires bool","bool",a);return "bool";}if(!numeric_type(a)&&strcmp(a,"unknown"))type_error(e->tok,"unary minus requires a number","numeric",a);return a;}case EX_BINARY:{const char*a=type_expr(e->a,scope),*b=type_expr(e->b,scope);TokenKind k=e->tok.kind;if(k==TK_AND||k==TK_OR){if(strcmp(a,"bool")&&strcmp(a,"unknown"))type_error(e->tok,"logical operator requires bool operands","bool",a);if(strcmp(b,"bool")&&strcmp(b,"unknown"))type_error(e->tok,"logical operator requires bool operands","bool",b);return "bool";}if(k==TK_EQ||k==TK_NE){if(strcmp(a,b)&&strcmp(a,"unknown")&&strcmp(b,"unknown")&&!(numeric_type(a)&&numeric_type(b)))type_error(e->tok,"incompatible equality operands",a,b);return "bool";}if(k==TK_LT||k==TK_LE||k==TK_GT||k==TK_GE){if((!numeric_type(a)||!numeric_type(b))&&strcmp(a,"unknown")&&strcmp(b,"unknown"))type_error(e->tok,"comparison requires numeric operands","numeric",!numeric_type(a)?a:b);return "bool";}if(k==TK_PLUS&& !strcmp(a,"str")&&!strcmp(b,"str"))return "str";if(!numeric_type(a)&&strcmp(a,"unknown"))type_error(e->tok,"arithmetic requires numbers","numeric",a);if(!numeric_type(b)&&strcmp(b,"unknown"))type_error(e->tok,"arithmetic requires numbers","numeric",b);return (!strcmp(a,"float")||!strcmp(b,"float"))?"float":"int";}}return "unknown";}
static void type_stmt(Stmt*s,TScope*scope,const char*ret){if(!s)return;switch(s->kind){case ST_BLOCK:{TScope child={0};child.parent=scope;for(size_t i=0;i<s->count;i++)type_stmt(s->items[i],&child,ret);break;}case ST_VAR:{const char*got=type_expr(s->expr,scope);const char*decl=s->type?canon_type(s->type):got;if(s->type&&strcmp(decl,got)&&strcmp(got,"unknown"))type_error(s->tok,"initializer type mismatch",decl,got);if(type_find(&(TScope){.vars=scope->vars,.parent=NULL},s->name))type_error(s->tok,"duplicate variable","unique name",s->name);else type_add(scope,s->name,decl,s->mut);break;}case ST_ASSIGN:{TBind*b=type_find(scope,s->name);const char*got=type_expr(s->expr,scope);if(!b)type_error(s->tok,"assignment to unknown variable","declared variable",s->name);else{if(!b->mut)type_error(s->tok,"cannot assign to immutable variable","mutable variable",s->name);if(strcmp(canon_type(b->type),got)&&strcmp(got,"unknown"))type_error(s->tok,"assignment type mismatch",b->type,got);}break;}case ST_EXPR:type_expr(s->expr,scope);break;case ST_IF:{const char*c=type_expr(s->condition,scope);if(strcmp(c,"bool")&&strcmp(c,"unknown"))type_error(s->tok,"if condition must be bool","bool",c);type_stmt(s->then_branch,scope,ret);type_stmt(s->else_branch,scope,ret);break;}case ST_WHILE:{const char*c=type_expr(s->condition,scope);if(strcmp(c,"bool")&&strcmp(c,"unknown"))type_error(s->tok,"while condition must be bool","bool",c);type_stmt(s->then_branch,scope,ret);break;}case ST_RETURN:{const char*got=s->expr?type_expr(s->expr,scope):"void";if(strcmp(ret,got)&&strcmp(got,"unknown"))type_error(s->tok,"return type mismatch",ret,got);break;}}}
static bool type_check_program(void){type_errors=false;for(Function*f=functions;f;f=f->next){for(Function*g=f->next;g;g=g->next)if(!strcmp(f->name,g->name))type_error(g->body->tok,"duplicate function","unique function name",g->name);TScope scope={0};for(size_t i=0;i<f->param_count;i++)type_add(&scope,f->params[i],f->types[i]?canon_type(f->types[i]):"unknown",false);type_stmt(f->body,&scope,canon_type(f->return_type?f->return_type:"void"));}return !type_errors;}

/* v0.6 native backend: emit portable C and invoke the host C compiler.
 * The resulting .tke is a native PE/ELF executable, not an interpreter wrapper.
 * C is a temporary bootstrap backend; the supported Tk subset is documented.
 */
static const char *c_type(const char *t){
    t=canon_type(t);
    if(!strcmp(t,"int"))return "long long";
    if(!strcmp(t,"float"))return "double";
    if(!strcmp(t,"str"))return "const char*";
    if(!strcmp(t,"bool"))return "int";
    if(!strcmp(t,"void")||!strcmp(t,"unknown"))return "void";
    return NULL;
}
static void c_string(FILE*out,const char*s){
    fputc('"',out);
    for(const unsigned char*p=(const unsigned char*)(s?s:"");*p;p++){
        switch(*p){case '\\':fputs("\\\\",out);break;case '"':fputs("\\\"",out);break;case '\n':fputs("\\n",out);break;case '\r':fputs("\\r",out);break;case '\t':fputs("\\t",out);break;default:if(*p<32||*p>=127)fprintf(out,"\\%03o",*p);else fputc(*p,out);}
    }
    fputc('"',out);
}
static bool c_emit_expr(FILE*out,Expr*e,TScope*scope){
    if(!e)return false;
    switch(e->kind){
    case EX_INT:fprintf(out,"%lldLL",e->i);return true;
    case EX_FLOAT:fprintf(out,"%.17g",e->f);return true;
    case EX_STRING:c_string(out,e->s);return true;
    case EX_BOOL:fputs(e->i?"1":"0",out);return true;
    case EX_VAR:fprintf(out,"%s",e->s);return true;
    case EX_UNARY:fprintf(out,"(%s",!strcmp(e->op,"-")?"-":"!");if(!c_emit_expr(out,e->a,scope))return false;fputc(')',out);return true;
    case EX_BINARY:{
        if((e->tok.kind==TK_EQ||e->tok.kind==TK_NE)&&!strcmp(type_expr(e->a,scope),"str")&&!strcmp(type_expr(e->b,scope),"str")){fputs("(",out);if(e->tok.kind==TK_NE)fputc('!',out);fputs("(strcmp(",out);if(!c_emit_expr(out,e->a,scope))return false;fputs(", ",out);if(!c_emit_expr(out,e->b,scope))return false;fputs(") == 0))",out);return true;}
        if(e->tok.kind==TK_PLUS&&!strcmp(type_expr(e->a,scope),"str")&&!strcmp(type_expr(e->b,scope),"str"))return false;
        if(e->tok.kind==TK_PERCENT&&(!strcmp(type_expr(e->a,scope),"float")||!strcmp(type_expr(e->b,scope),"float")))return false;
        if(e->tok.kind==TK_SLASH){bool fl=!strcmp(type_expr(e->a,scope),"float")||!strcmp(type_expr(e->b,scope),"float");fprintf(out,fl?"tk_div_f64(":"tk_div_i64(");if(!c_emit_expr(out,e->a,scope))return false;fputs(", ",out);if(!c_emit_expr(out,e->b,scope))return false;fputc(')',out);return true;}
        if(e->tok.kind==TK_PERCENT){fputs("tk_mod_i64(",out);if(!c_emit_expr(out,e->a,scope))return false;fputs(", ",out);if(!c_emit_expr(out,e->b,scope))return false;fputc(')',out);return true;}
        const char*op=NULL;switch(e->tok.kind){case TK_PLUS:op="+";break;case TK_MINUS:op="-";break;case TK_STAR:op="*";break;case TK_SLASH:op="/";break;case TK_PERCENT:op="%";break;case TK_EQ:op="==";break;case TK_NE:op="!=";break;case TK_LT:op="<";break;case TK_LE:op="<=";break;case TK_GT:op=">";break;case TK_GE:op=">=";break;case TK_AND:op="&&";break;case TK_OR:op="||";break;default:return false;}
        fputc('(',out);if(!c_emit_expr(out,e->a,scope))return false;fprintf(out," %s ",op);if(!c_emit_expr(out,e->b,scope))return false;fputc(')',out);return true;
    }
    case EX_CALL:
        if(!strcmp(e->s,"out")||!strcmp(e->s,"print")||!strcmp(e->s,"gui.calculator"))return false;
        fprintf(out,"tk_fn_%s(",e->s);for(size_t i=0;i<e->argc;i++){if(i)fputs(", ",out);if(!c_emit_expr(out,e->args[i],scope))return false;}fputc(')',out);return true;
    }
    return false;
}
static bool c_emit_stmt(FILE*out,Stmt*s,TScope*scope,int depth){
    if(!s)return true;
    switch(s->kind){
    case ST_BLOCK:{TScope child={0};child.parent=scope;fputs("{\n",out);for(size_t i=0;i<s->count;i++)if(!c_emit_stmt(out,s->items[i],&child,depth+1))return false;for(int i=0;i<depth;i++)fputs("  ",out);fputs("}\n",out);return true;}
    case ST_VAR:{const char*t= s->type?canon_type(s->type):type_expr(s->expr,scope);const char*ct=c_type(t);if(!ct||!strcmp(ct,"void"))return false;for(int i=0;i<depth;i++)fputs("  ",out);if(!s->mut&&strncmp(ct,"const ",6)!=0)fputs("const ",out);fprintf(out,"%s %s = ",ct,s->name);if(!c_emit_expr(out,s->expr,scope))return false;fputs(";\n",out);type_add(scope,s->name,t,s->mut);return true;}
    case ST_ASSIGN:for(int i=0;i<depth;i++)fputs("  ",out);fprintf(out,"%s = ",s->name);if(!c_emit_expr(out,s->expr,scope))return false;fputs(";\n",out);return true;
    case ST_EXPR:{Expr*e=s->expr;if(e&&e->kind==EX_CALL&&(!strcmp(e->s,"out")||!strcmp(e->s,"print"))){for(size_t i=0;i<e->argc;i++){if(i){for(int j=0;j<depth;j++)fputs("  ",out);fputs("printf(\" \");\n",out);}const char*t=type_expr(e->args[i],scope);for(int j=0;j<depth;j++)fputs("  ",out);if(!strcmp(t,"float"))fputs("printf(\"%.15g\", (double)(",out);else if(!strcmp(t,"str"))fputs("printf(\"%s\", (const char*)(",out);else if(!strcmp(t,"bool"))fputs("printf(\"%s\", (",out);else fputs("printf(\"%lld\", (long long)(",out);if(!c_emit_expr(out,e->args[i],scope))return false;if(!strcmp(t,"bool"))fputs(") ? \"true\" : \"false\");\n",out);else fputs("));\n",out);}for(int j=0;j<depth;j++)fputs("  ",out);fputs("putchar('\\n');\n",out);return true;}for(int i=0;i<depth;i++)fputs("  ",out);fputs("(void)(",out);if(!c_emit_expr(out,e,scope))return false;fputs(");\n",out);return true;}
    case ST_IF:for(int i=0;i<depth;i++)fputs("  ",out);fputs("if (",out);if(!c_emit_expr(out,s->condition,scope))return false;fputs(") ",out);if(!c_emit_stmt(out,s->then_branch,scope,depth))return false;if(s->else_branch){for(int i=0;i<depth;i++)fputs("  ",out);fputs("else ",out);if(!c_emit_stmt(out,s->else_branch,scope,depth))return false;}return true;
    case ST_WHILE:for(int i=0;i<depth;i++)fputs("  ",out);fputs("while (",out);if(!c_emit_expr(out,s->condition,scope))return false;fputs(") ",out);if(!c_emit_stmt(out,s->then_branch,scope,depth))return false;return true;
    case ST_RETURN:for(int i=0;i<depth;i++)fputs("  ",out);fputs("return",out);if(s->expr){fputc(' ',out);if(!c_emit_expr(out,s->expr,scope))return false;}fputs(";\n",out);return true;
    }
    return false;
}
static bool c_emit_program(FILE*out){
    fputs("#include <stdio.h>\n#include <stdint.h>\n#include <stdbool.h>\n#include <string.h>\n#include <stdlib.h>\n#include <limits.h>\nstatic inline long long tk_div_i64(long long a,long long b){if(!b){fputs(\"Tk runtime error: division by zero\\n\",stderr);exit(1);}if(a==LLONG_MIN&&b==-1){fputs(\"Tk runtime error: integer overflow\\n\",stderr);exit(1);}return a/b;}\nstatic inline long long tk_mod_i64(long long a,long long b){if(!b){fputs(\"Tk runtime error: remainder by zero\\n\",stderr);exit(1);}if(a==LLONG_MIN&&b==-1){fputs(\"Tk runtime error: integer overflow\\n\",stderr);exit(1);}return a%b;}\nstatic inline double tk_div_f64(double a,double b){if(b==0.0){fputs(\"Tk runtime error: division by zero\\n\",stderr);exit(1);}return a/b;}\n\n",out);
    for(Function*f=functions;f;f=f->next){const char*rt=c_type(f->return_type?f->return_type:"void");if(!rt)return false;fprintf(out,"%s tk_fn_%s(",rt,f->name);if(!f->param_count)fputs("void",out);for(size_t i=0;i<f->param_count;i++){const char*pt=c_type(f->types[i]?f->types[i]:"i32");if(!pt||!strcmp(pt,"void"))return false;if(i)fputs(", ",out);fprintf(out,"%s %s",pt,f->params[i]);}fputs(");\n",out);}
    fputc('\n',out);
    for(Function*f=functions;f;f=f->next){const char*rt=c_type(f->return_type?f->return_type:"void");fprintf(out,"%s tk_fn_%s(",rt,f->name);if(!f->param_count)fputs("void",out);for(size_t i=0;i<f->param_count;i++){const char*pt=c_type(f->types[i]?f->types[i]:"i32");if(i)fputs(", ",out);fprintf(out,"%s %s",pt,f->params[i]);}fputs(") ",out);TScope scope={0};for(size_t i=0;i<f->param_count;i++)type_add(&scope,f->params[i],f->types[i]?f->types[i]:"i32",false);if(!c_emit_stmt(out,f->body,&scope,0))return false;fputc('\n',out);}
    fputs("int main(void) { return (int)tk_fn_main(); }\n",out);return !ferror(out);
}
static bool has_suffix(const char*s,const char*suf){size_t a=strlen(s),b=strlen(suf);return a>=b&&!strcmp(s+a-b,suf);}
static char *default_tke_path(const char*src){size_t n=strlen(src);char*p=malloc(n+5);strcpy(p,src);if(has_suffix(p,".tk"))p[n-3]=0;strcat(p,".tke");return p;}
static bool safe_shell_path(const char*p){const char*bad="\"\n\r$`;&|<>%!^";for(;*p;p++)if(strchr(bad,*p))return false;return true;}
static int command_build(const char*src,const char*outpath){
    if(!has_suffix(outpath,".tke")){fprintf(stderr,"TK-B001: output filename must end in .tke\n");return 2;}
    if(!safe_shell_path(src)||!safe_shell_path(outpath)){fprintf(stderr,"TK-B001: shell-special characters in paths are not supported\n");return 2;}
    size_t len=0;char*text=read_file(src,&len);if(!text){fprintf(stderr,"TK-I001: cannot read file: %s\n",src);return 2;}
    Tokens ts={0};if(!lex_all(text,len,&ts)){free(ts.v);free(text);return 1;}Parser p={text,&ts,0,false};functions=parse_program(&p);if(p.failed){free(ts.v);free(text);return 1;}
    Function*mf=find_function("main");if(!mf){fprintf(stderr,"TK-S001: program must define fn main()\n");free(ts.v);free(text);return 1;}if(mf->param_count){fprintf(stderr,"TK-B002: native entry fn main() cannot take parameters\n");free(ts.v);free(text);return 1;}if(strcmp(canon_type(mf->return_type?mf->return_type:"void"),"int")){fprintf(stderr,"TK-B002: native fn main() must return an integer type (for example i32)\n");free(ts.v);free(text);return 1;}if(!type_check_program()){free(ts.v);free(text);return 1;}
    size_t tn=strlen(outpath)+12;char*tmp=malloc(tn);snprintf(tmp,tn,"%s.tkgen.c",outpath);FILE*f=fopen(tmp,"wb");if(!f){fprintf(stderr,"TK-B003: cannot create temporary C source\n");free(tmp);free(ts.v);free(text);return 2;}
    bool ok=c_emit_program(f);if(fclose(f)!=0)ok=false;if(!ok){fprintf(stderr,"TK-B004: program uses a feature not yet supported by the native backend\n");remove(tmp);free(tmp);free(ts.v);free(text);return 1;}
    char*cmd=malloc(strlen(tmp)+strlen(outpath)+128);snprintf(cmd,strlen(tmp)+strlen(outpath)+128,"cc -std=c11 -O2 -Wall -Wextra -Wpedantic \"%s\" -o \"%s\"",tmp,outpath);fprintf(stdout,"Tk native build: %s -> %s\n",src,outpath);int rc=system(cmd);remove(tmp);free(cmd);free(tmp);free(ts.v);free(text);if(rc!=0){fprintf(stderr,"TK-B005: native C compiler failed (ensure GCC/Clang is installed and on PATH)\n");return 1;}puts("Build successful: native executable created.");return 0;
}

static int command_ast(const char*path){size_t len=0;char*src=read_file(path,&len);if(!src){fprintf(stderr,"TK-I001: cannot read file: %s\n",path);return 2;}Tokens ts={0};if(!lex_all(src,len,&ts)){free(ts.v);free(src);return 1;}Parser p={src,&ts,0,false};functions=parse_program(&p);if(p.failed){free(ts.v);free(src);return 1;}printf("{\n  \"language\": \"Tk\",\n  \"version\": \"0.3.0\",\n  \"node\": \"Program\",\n  \"functions\": [");bool first=true;for(Function*f=functions;f;f=f->next){printf("%s\n    {\"node\":\"Function\",\"name\":\"%s\",\"parameters\":[",first?"":",",f->name);for(size_t i=0;i<f->param_count;i++)printf("%s{\"name\":\"%s\",\"type\":\"%s\"}",i?",":"",f->params[i],f->types[i]?f->types[i]:"inferred");printf("],\"return_type\":\"%s\"}",f->return_type?f->return_type:"void");first=false;}printf("\n  ]\n}\n");free(ts.v);free(src);return 0;}

static int run_program(const char*path,bool run){size_t len=0;char*src=read_file(path,&len);if(!src){fprintf(stderr,"TK-I001: cannot read file: %s\n",path);return 2;}Tokens ts={0};bool lexok=lex_all(src,len,&ts);if(!lexok){free(ts.v);free(src);return 1;}Parser p={src,&ts,0,false};functions=parse_program(&p);if(p.failed){free(ts.v);free(src);return 1;}Function*mainf=functions;while(mainf&&strcmp(mainf->name,"main"))mainf=mainf->next;if(!mainf){fprintf(stderr,"TK-S001: program must define fn main()\n");free(ts.v);free(src);return 1;}if(!type_check_program()){free(ts.v);free(src);return 1;}if(run){runtime_failed=false;Value result=call_function("main",NULL,0,(Token){0},0);if(runtime_failed){free(ts.v);free(src);return 1;}if(result.kind==V_INT){int code=(int)(result.i&255);free(ts.v);free(src);return code;}free(ts.v);free(src);return 0;}size_t fn_count=0;for(Function*f=functions;f;f=f->next)fn_count++;printf("OK: parsed %s (%zu function%s)\n",path,fn_count,fn_count==1?"":"s");free(ts.v);free(src);return 0;}
static int command_tokens(const char*path){size_t len=0;char*src=read_file(path,&len);if(!src){fprintf(stderr,"TK-I001: cannot read file: %s\n",path);return 2;}Lexer l={src,len,0,1,1,false};for(;;){Token t=next_token(&l);printf("%u:%u %-9s ",t.line,t.col,names[t.kind]);if(t.length)printf("%.*s",(int)t.length,src+t.start);putchar('\n');if(t.kind==TK_EOF)break;}free(src);return l.failed?1:0;}
static void usage(void){puts("Tk bootstrap 0.7.0\nUsage:\n  tk --version                 Show compiler version\n  tk keywords                  List the 100 reserved keywords\n  tk keyword <word>            Explain one keyword\n  tk tokens <file.tk>          Print tokens\n  tk check <file.tk>           Parse and type-check\n  tk run <file.tk>             Interpret a Tk program\n  tk ast <file.tk>             Export AST summary\n  tk build <file.tk> [-o x.tke] Build a native executable");}
int main(int argc,char**argv){if(argc==2&&!strcmp(argv[1],"keywords"))return command_keywords();if(argc==3&&!strcmp(argv[1],"keyword"))return command_keyword(argv[2]);if(argc==2&&(!strcmp(argv[1],"--version")||!strcmp(argv[1],"-V"))){puts("Tk bootstrap 0.7.0 (C11 bootstrap; 100-word keyword registry; experimental native C backend)");return 0;}if(argc==3&&!strcmp(argv[1],"build")){char*out=default_tke_path(argv[2]);int r=command_build(argv[2],out);free(out);return r;}if(argc==5&&!strcmp(argv[1],"build")&&!strcmp(argv[3],"-o"))return command_build(argv[2],argv[4]);if(argc!=3){usage();return 2;}if(!strcmp(argv[1],"tokens"))return command_tokens(argv[2]);if(!strcmp(argv[1],"ast"))return command_ast(argv[2]);if(!strcmp(argv[1],"check"))return run_program(argv[2],false);if(!strcmp(argv[1],"run"))return run_program(argv[2],true);usage();return 2;}
