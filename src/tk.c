/* Tk — Token Programming Language
 * Copyright (C) 2026 elvasi
 * Licensed under GPL-3.0; see LICENSE and NOTICE.
 */
/* Tk v0.2 bootstrap: lexer, parser, AST and small tree-walking interpreter.
 * Temporary bootstrap implementation in C11; Tk itself is the target language.
 */
#ifndef _WIN32
#define _POSIX_C_SOURCE 200809L
#include <sys/wait.h>
#include <unistd.h>
#endif
#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <limits.h>
#include <errno.h>
#include "compact_aliases.h"

typedef enum {
    TK_EOF, TK_IDENT, TK_INT, TK_FLOAT, TK_STRING,
    TK_HASH, TK_LPAREN, TK_RPAREN, TK_LBRACE, TK_RBRACE,
    TK_LBRACKET, TK_RBRACKET, TK_COMMA, TK_COLON, TK_SEMI,
    TK_DOT, TK_QUESTION, TK_PLUS, TK_MINUS, TK_STAR, TK_SLASH,
    TK_PERCENT, TK_ASSIGN, TK_EQ, TK_NE, TK_LT, TK_GT, TK_LE,
    TK_GE, TK_AND, TK_OR, TK_NOT, TK_BIT_AND, TK_BIT_OR,
    TK_BIT_XOR, TK_SHL, TK_SHR, TK_ARROW, TK_FATARROW, TK_ERROR, TK_DOTDOT, TK_DOTDOTEQ, TK_BIT_NOT,
    TK_PLUS_ASSIGN, TK_MINUS_ASSIGN, TK_STAR_ASSIGN, TK_SLASH_ASSIGN, TK_PERCENT_ASSIGN
} TokenKind;
typedef struct { TokenKind kind; size_t start, length; unsigned line, col; } Token;
typedef struct { const char *src; size_t len, pos; unsigned line, col; bool failed; } Lexer;
static const char *names[] = {
    "EOF","IDENT","INT","FLOAT","STRING","HASH","LPAREN","RPAREN","LBRACE","RBRACE",
    "LBRACKET","RBRACKET","COMMA","COLON","SEMI","DOT","QUESTION","PLUS","MINUS","STAR",
    "SLASH","PERCENT","ASSIGN","EQ","NE","LT","GT","LE","GE","AND","OR","NOT","BIT_AND",
    "BIT_OR","BIT_XOR","SHL","SHR","ARROW","FATARROW","ERROR","DOTDOT","DOTDOTEQ","BIT_NOT",
    "PLUS_ASSIGN","MINUS_ASSIGN","STAR_ASSIGN","SLASH_ASSIGN","PERCENT_ASSIGN"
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
 if(digit_(c)){
  /* Integer literals: decimal, 0x hex, 0b binary, single
   * underscores between digits (1_000, 0xFF_FF). A letter or
   * underscore glued to a number is one invalid literal. */
  if(c=='0'&&(peek(l)=='x'||peek(l)=='X'||peek(l)=='b'||peek(l)=='B')){
   bool hex=(peek(l)=='x'||peek(l)=='X');advance(l);
   bool any=false,prev_digit=false,bad=false;
   while(alpha_(peek(l))||digit_(peek(l))){
    char d=peek(l);
    bool ok=hex?isxdigit((unsigned char)d):(d=='0'||d=='1');
    if(d=='_'){if(!prev_digit)bad=true;prev_digit=false;}
    else if(ok){any=true;prev_digit=true;}
    else{bad=true;prev_digit=false;}
    advance(l);
   }
   if(!any||bad||!prev_digit){lex_error(l,ln,col,"invalid integer literal");return make_token(l,TK_ERROR,s,ln,col);}
   return make_token(l,TK_INT,s,ln,col);
  }
  while(digit_(peek(l))||peek(l)=='_')advance(l);
  bool fl=false;
  if(peek(l)=='.'&&digit_(peek2(l))){fl=true;advance(l);while(digit_(peek(l))||peek(l)=='_')advance(l);}
  if(peek(l)=='e'||peek(l)=='E'){size_t pp=l->pos;unsigned cc=l->col;advance(l);if(peek(l)=='+'||peek(l)=='-')advance(l);if(digit_(peek(l))){fl=true;while(digit_(peek(l))||peek(l)=='_')advance(l);}else{l->pos=pp;l->col=cc;}}
  if(alpha_(peek(l))){while(alpha_(peek(l))||digit_(peek(l)))advance(l);lex_error(l,ln,col,"invalid numeric literal");return make_token(l,TK_ERROR,s,ln,col);}
  return make_token(l,fl?TK_FLOAT:TK_INT,s,ln,col);
 }
 if(c=='"'){while(peek(l)&&peek(l)!='"'){if(peek(l)=='\n'){lex_error(l,ln,col,"newline in string literal");return make_token(l,TK_ERROR,s,ln,col);}if(advance(l)=='\\'&&peek(l))advance(l);}if(!match(l,'"')){lex_error(l,ln,col,"unterminated string literal");return make_token(l,TK_ERROR,s,ln,col);}return make_token(l,TK_STRING,s,ln,col);}
#define ONE(ch,k) case ch:return make_token(l,k,s,ln,col)
 switch(c){ONE('#',TK_HASH);ONE('(',TK_LPAREN);ONE(')',TK_RPAREN);ONE('{',TK_LBRACE);ONE('}',TK_RBRACE);ONE('[',TK_LBRACKET);ONE(']',TK_RBRACKET);ONE(',',TK_COMMA);ONE(':',TK_COLON);ONE(';',TK_SEMI);ONE('?',TK_QUESTION);
 case '.':if(match(l,'.'))return make_token(l,match(l,'=')?TK_DOTDOTEQ:TK_DOTDOT,s,ln,col);return make_token(l,TK_DOT,s,ln,col);
 case '+':return make_token(l,match(l,'=')?TK_PLUS_ASSIGN:TK_PLUS,s,ln,col);
 case '-':return make_token(l,match(l,'>')?TK_ARROW:match(l,'=')?TK_MINUS_ASSIGN:TK_MINUS,s,ln,col);
 case '*':return make_token(l,match(l,'=')?TK_STAR_ASSIGN:TK_STAR,s,ln,col);
 case '%':return make_token(l,match(l,'=')?TK_PERCENT_ASSIGN:TK_PERCENT,s,ln,col);
 case '=':if(match(l,'='))return make_token(l,TK_EQ,s,ln,col);if(match(l,'>'))return make_token(l,TK_FATARROW,s,ln,col);return make_token(l,TK_ASSIGN,s,ln,col);
 case '!':return make_token(l,match(l,'=')?TK_NE:TK_NOT,s,ln,col);
 case '<':if(match(l,'='))return make_token(l,TK_LE,s,ln,col);if(match(l,'<'))return make_token(l,TK_SHL,s,ln,col);return make_token(l,TK_LT,s,ln,col);
 case '>':if(match(l,'='))return make_token(l,TK_GE,s,ln,col);if(match(l,'>'))return make_token(l,TK_SHR,s,ln,col);return make_token(l,TK_GT,s,ln,col);
 case '&':return make_token(l,match(l,'&')?TK_AND:TK_BIT_AND,s,ln,col);case '|':return make_token(l,match(l,'|')?TK_OR:TK_BIT_OR,s,ln,col);case '^':return make_token(l,TK_BIT_XOR,s,ln,col);case '~':return make_token(l,TK_BIT_NOT,s,ln,col);case '/':return make_token(l,match(l,'=')?TK_SLASH_ASSIGN:TK_SLASH,s,ln,col);
 default:lex_error(l,ln,col,"unexpected character");return make_token(l,TK_ERROR,s,ln,col);}
#undef ONE
}
typedef struct {Token *v;size_t n,cap;} Tokens;
static void push_token(Tokens*t,Token x){if(t->n==t->cap){t->cap=t->cap?t->cap*2:128;t->v=realloc(t->v,t->cap*sizeof(Token));if(!t->v){fprintf(stderr,"out of memory\n");exit(2);}}t->v[t->n++]=x;}
static char *read_file(const char*path,size_t*length){FILE*f=fopen(path,"rb");if(!f)return NULL;if(fseek(f,0,SEEK_END)){fclose(f);return NULL;}long n=ftell(f);if(n<0){fclose(f);return NULL;}rewind(f);char*b=malloc((size_t)n+1);if(!b){fclose(f);return NULL;}size_t got=fread(b,1,(size_t)n,f);fclose(f);if(got!=(size_t)n){free(b);return NULL;}b[got]=0;if(got>=3&&(unsigned char)b[0]==0xEF&&(unsigned char)b[1]==0xBB&&(unsigned char)b[2]==0xBF){memmove(b,b+3,got-2);got-=3;}*length=got;return b;}
static bool lex_all(const char*src,size_t len,Tokens*out){Lexer l={src,len,0,1,1,false};for(;;){Token t=next_token(&l);push_token(out,t);if(t.kind==TK_EOF)break;}return !l.failed;}

typedef enum {EX_INT,EX_FLOAT,EX_STRING,EX_BOOL,EX_VAR,EX_UNARY,EX_BINARY,EX_CALL,EX_ARRAY,EX_INDEX,EX_STRUCT,EX_FIELD} ExprKind;
typedef struct Expr Expr;typedef struct Stmt Stmt;typedef struct Function Function;
struct Expr{ExprKind kind;Token tok;char op[4];long long i;double f;char*s;Expr*a,*b;Expr**args;char**names;size_t argc;bool paren;};
typedef enum {ST_BLOCK,ST_VAR,ST_ASSIGN,ST_EXPR,ST_IF,ST_WHILE,ST_RETURN,ST_BREAK,ST_CONTINUE,ST_INDEX_ASSIGN,ST_FOR,ST_FIELD_ASSIGN,ST_MATCH,ST_INDEX_FIELD_ASSIGN} StmtKind;
struct Stmt{StmtKind kind;Token tok;char*name;char*type;bool mut;bool inclusive;Expr*expr;Expr*condition;Expr*step;Stmt*then_branch,*else_branch;Stmt**items;size_t count;};
struct Function{char*name;char**params;char**types;bool*muts;size_t param_count;char*return_type;Stmt*body;Function*next;};
typedef struct StructDecl{char*name;char**fields;char**types;size_t count;struct StructDecl*next;}StructDecl;
typedef struct EnumDecl{char*name;char**variants;char**payloads;size_t count;struct EnumDecl*next;}EnumDecl;
typedef struct ConstDecl{char*name;char*type;Expr*expr;struct ConstDecl*next;}ConstDecl;
static ConstDecl*const_decls=NULL;
static ConstDecl*find_const(const char*n){for(ConstDecl*d=const_decls;d;d=d->next)if(!strcmp(d->name,n))return d;return NULL;}
static StructDecl*struct_decls=NULL;
static EnumDecl*enum_decls=NULL;
static StructDecl*find_struct(const char*n){for(StructDecl*d=struct_decls;d;d=d->next)if(!strcmp(d->name,n))return d;return NULL;}
static EnumDecl*find_enum(const char*n){for(EnumDecl*d=enum_decls;d;d=d->next)if(!strcmp(d->name,n))return d;return NULL;}
static int struct_field_index(StructDecl*d,const char*n){for(size_t i=0;i<d->count;i++)if(!strcmp(d->fields[i],n))return (int)i;return -1;}
static int enum_variant_index(EnumDecl*d,const char*n){for(size_t i=0;i<d->count;i++)if(!strcmp(d->variants[i],n))return (int)i;return -1;}
typedef struct{const char*src;Tokens*t;size_t p;bool failed;bool intmin_ok;} Parser;
static Token*cur(Parser*p){return&p->t->v[p->p];}static Token*prev(Parser*p){return&p->t->v[p->p-1];}static bool is(Parser*p,TokenKind k){return cur(p)->kind==k;}static bool word(Parser*p,const char*w){Token*t=cur(p);return t->kind==TK_IDENT&&t->length==strlen(w)&&!memcmp(p->src+t->start,w,t->length);}static bool accept(Parser*p,TokenKind k){if(is(p,k)){p->p++;return true;}return false;}static bool accept_word(Parser*p,const char*w){if(word(p,w)){p->p++;return true;}for(size_t i=0;i<sizeof(tk_compact_aliases)/sizeof(tk_compact_aliases[0]);i++)if(!strcmp(w,tk_compact_aliases[i].long_form)&&word(p,tk_compact_aliases[i].short_form)){p->p++;return true;}return false;}

/* Tk v0.7 canonical keyword registry. The registry is language metadata;
 * only entries marked active have parser/runtime semantics in this release
 * and cannot be used as identifiers. Reserved entries are contextual:
 * usable as ordinary names (stack, target, test, ...) until future
 * syntax claims them, matching the Tk-written scanner. */
typedef struct { const char *word, *area, *meaning; bool active; } TkKeyword;
#include "keywords.h"
#define TK_KEYWORD_COUNT (sizeof(tk_keywords)/sizeof(tk_keywords[0]))
static const TkKeyword *tk_find_keyword(const char *s,size_t n){
 for(size_t i=0;i<TK_KEYWORD_COUNT;i++)if(strlen(tk_keywords[i].word)==n&&!memcmp(tk_keywords[i].word,s,n))return &tk_keywords[i];
 return NULL;
}
static bool tk_is_reserved_token(Parser *p,Token t){
 if(t.kind!=TK_IDENT)return false;
 const TkKeyword*k=tk_find_keyword(p->src+t.start,t.length);
 if(k&&k->active)return true;
 for(size_t i=0;i<sizeof(tk_compact_aliases)/sizeof(tk_compact_aliases[0]);i++)
   if(strlen(tk_compact_aliases[i].short_form)==t.length&&!memcmp(p->src+t.start,tk_compact_aliases[i].short_form,t.length))return true;
 return false;
}
static int command_keywords(void){printf("Tk v0.7 keyword registry: %zu entries\n",(size_t)TK_KEYWORD_COUNT);for(size_t i=0;i<TK_KEYWORD_COUNT;i++)printf("%-10s %-16s %s [%s]\n",tk_keywords[i].word,tk_keywords[i].area,tk_keywords[i].meaning,tk_keywords[i].active?"active":"reserved");return 0;}
static int command_keyword(const char *w){const TkKeyword*k=tk_find_keyword(w,strlen(w));if(!k){printf("'%s' is not a Tk reserved keyword.\n",w);return 1;}printf("%s\nCategory: %s\nStatus: %s\nMeaning: %s\n",k->word,k->area,k->active?"active in v0.7":"contextual: reserved for future syntax, usable as a name today",k->meaning);return 0;}

static void parse_error(Parser*p,const char*m){Token*t=cur(p);fprintf(stderr,"TK-P001: %u:%u: %s (near '%.*s')\n",t->line,t->col,m,(int)t->length,p->src+t->start);p->failed=true;}
static bool expect(Parser*p,TokenKind k,const char*m){if(k==TK_IDENT&&is(p,TK_IDENT)&&tk_is_reserved_token(p,*cur(p))){parse_error(p,"reserved keyword cannot be used as an identifier");return false;}if(accept(p,k))return true;parse_error(p,m);return false;}
static char*tok_text(Parser*p,Token t){char*s=malloc(t.length+1);memcpy(s,p->src+t.start,t.length);s[t.length]=0;return s;}
static Expr*new_expr(ExprKind k,Token t){Expr*e=calloc(1,sizeof(*e));if(!e)exit(2);e->kind=k;e->tok=t;return e;}
static Stmt*new_stmt(StmtKind k,Token t){Stmt*s=calloc(1,sizeof(*s));if(!s)exit(2);s->kind=k;s->tok=t;return s;}
static int precedence(TokenKind k){switch(k){case TK_OR:return 1;case TK_AND:return 2;case TK_BIT_OR:return 3;case TK_BIT_XOR:return 4;case TK_BIT_AND:return 5;case TK_EQ:case TK_NE:return 6;case TK_LT:case TK_LE:case TK_GT:case TK_GE:return 7;case TK_SHL:case TK_SHR:return 8;case TK_PLUS:case TK_MINUS:return 9;case TK_STAR:case TK_SLASH:case TK_PERCENT:return 10;default:return 0;}}
static Expr*parse_expr(Parser*p,int minp);
static bool is_compound_assign(TokenKind k){return k==TK_PLUS_ASSIGN||k==TK_MINUS_ASSIGN||k==TK_STAR_ASSIGN||k==TK_SLASH_ASSIGN||k==TK_PERCENT_ASSIGN;}
static Expr*var_expr(Parser*p,Token t){Expr*e=new_expr(EX_VAR,t);e->s=tok_text(p,t);return e;}
static Expr*index_expr(Expr*base,Token t,Expr*index){Expr*e=new_expr(EX_INDEX,t);e->a=base;e->b=index;return e;}
static Expr*field_expr(Parser*p,Expr*base,Token field){Expr*e=new_expr(EX_FIELD,field);e->a=base;e->s=tok_text(p,field);return e;}
/* Parse the right-hand side of `lhs op= rhs` (cur(p) is the compound
 * operator) and return the desugared value expression `lhs op rhs`.
 * For index targets the index node is shared between the statement
 * target and this synthesized read, exactly as in `a[i] = a[i] op rhs`. */
static Expr*compound_rhs(Parser*p,Token op,Expr*lhs){
 TokenKind binary=op.kind==TK_PLUS_ASSIGN?TK_PLUS:op.kind==TK_MINUS_ASSIGN?TK_MINUS:op.kind==TK_STAR_ASSIGN?TK_STAR:op.kind==TK_SLASH_ASSIGN?TK_SLASH:TK_PERCENT;
 p->p++;
 Expr*e=new_expr(EX_BINARY,op);e->tok.kind=binary;strncpy(e->op,names[binary],3);
 e->a=lhs;e->b=parse_expr(p,1);return e;
}

/* Integer literal value and range state, mirroring the Tk scanner:
 * 0 invalid, 1 fits i64, 2 magnitude exactly 2^63 (valid only
 * after unary minus, as INT_MIN), 3 too large. */
static int tk_int_literal(const char*src,size_t start,size_t len,long long*out){
    size_t i=0;int base=10;
    if(len>2&&src[start]=='0'&&(src[start+1]=='x'||src[start+1]=='X')){base=16;i=2;}
    else if(len>2&&src[start]=='0'&&(src[start+1]=='b'||src[start+1]=='B')){base=2;i=2;}
    unsigned long long limit=9223372036854775808ULL;
    unsigned long long v=0;bool any=false,prev_digit=false,over=false;
    for(;i<len;i++){
        char c=src[start+i];
        if(c=='_'){if(!prev_digit)return 0;prev_digit=false;continue;}
        int d;
        if(c>='0'&&c<='9')d=c-'0';
        else if(c>='a'&&c<='f')d=c-'a'+10;
        else if(c>='A'&&c<='F')d=c-'A'+10;
        else return 0;
        if(d>=base)return 0;
        any=true;prev_digit=true;
        if(!over){
            if(v>(limit-(unsigned long long)d)/(unsigned long long)base)over=true;
            else v=v*(unsigned long long)base+(unsigned long long)d;
        }
    }
    if(!any||!prev_digit)return 0;
    if(over||v>limit)return 3;
    if(v==limit){*out=LLONG_MIN;return 2;}
    *out=(long long)v;return 1;
}
/* Float literal bounds, mirroring the Tk checker: at most 15
 * significant digits, exponent -15..15, scaled thousandths fit. */
static bool tk_float_literal_ok(const char*src,size_t start,size_t len){
    int sig=0,frac=0,exp10=0;bool dot=false,nonzero=false;
    size_t i=0;
    for(;i<len;i++){
        char c=src[start+i];
        if(c=='_'){
            if(i==0||i+1>=len)return false;
            if(!digit_(src[start+i-1])||!digit_(src[start+i+1]))return false;
        }else if(c=='.')dot=true;
        else if(c=='e'||c=='E'){
            int sign=1;i++;
            if(i<len&&(src[start+i]=='+'||src[start+i]=='-')){if(src[start+i]=='-')sign=-1;i++;}
            int ev=0,ed=0;
            for(;i<len;i++){
                char d=src[start+i];
                if(d=='_'){
                    if(i==0||i+1>=len||!digit_(src[start+i-1])||!digit_(src[start+i+1]))return false;
                }else if(digit_(d)){ev=ev*10+(d-'0');ed++;if(ev>99)return false;}
                else return false;
            }
            if(!ed)return false;
            exp10=sign*ev;
            break;
        }else if(digit_(c)){
            if(dot)frac++;
            if(c!='0')nonzero=true;
            if(nonzero)sig++;
        }else return false;
    }
    if(sig>15)return false;
    if(exp10>15||exp10<-15)return false;
    if(frac-exp10>15)return false;
    int scale=exp10-frac+3;
    if(scale>0&&sig+scale>18)return false;
    return true;
}
static Expr*parse_primary(Parser*p){Token t=*cur(p);if(accept(p,TK_INT)){Expr*e=new_expr(EX_INT,t);int state=tk_int_literal(p->src,t.start,t.length,&e->i);if(state==0||state==3||(state==2&&!p->intmin_ok)){fprintf(stderr,"TK-P001: %u:%u: integer literal out of range\n",t.line,t.col);p->failed=true;}p->intmin_ok=false;return e;}if(accept(p,TK_FLOAT)){Expr*e=new_expr(EX_FLOAT,t);char buf[128];size_t j=0;for(size_t i=0;i<t.length&&j+1<sizeof(buf);i++){char c=p->src[t.start+i];if(c!='_')buf[j++]=c;}buf[j]=0;errno=0;e->f=strtod(buf,NULL);if(errno==ERANGE||!tk_float_literal_ok(p->src,t.start,t.length)){fprintf(stderr,"TK-P001: %u:%u: float literal out of supported range\n",t.line,t.col);p->failed=true;}return e;}if(accept(p,TK_STRING)){Expr*e=new_expr(EX_STRING,t);size_t n=t.length>=2?t.length-2:0;e->s=calloc(n+1,1);size_t j=0;for(size_t i=0;i<n;i++){char c=p->src[t.start+1+i];if(c=='\\'&&i+1<n){char q=p->src[t.start+1+(++i)];switch(q){case 'n':c='\n';break;case 't':c='\t';break;case 'r':c='\r';break;case '\\':c='\\';break;case '"':c='"';break;default:fprintf(stderr,"TK-P001: %u:%u: unknown escape sequence \\%c\n",t.line,t.col,q);p->failed=true;c=q;}}e->s[j++]=c;}e->s[j]=0;return e;}if(accept_word(p,"true")||accept_word(p,"false")){Expr*e=new_expr(EX_BOOL,t);e->i=(t.length==4);return e;}if(tk_is_reserved_token(p,t)){parse_error(p,"reserved keyword is not valid in this expression position");return new_expr(EX_INT,t);}if(accept(p,TK_IDENT)){Expr*e=new_expr(EX_VAR,t);e->s=tok_text(p,t);
 if(is(p,TK_LBRACE)&&find_struct(e->s)){p->p++;e->kind=EX_STRUCT;if(!is(p,TK_RBRACE)){do{if(!expect(p,TK_IDENT,"expected field name"))break;e->names=realloc(e->names,(e->argc+1)*sizeof(char*));e->names[e->argc]=tok_text(p,*prev(p));expect(p,TK_COLON,"expected ':' after field name");e->args=realloc(e->args,(e->argc+1)*sizeof(Expr*));e->args[e->argc]=parse_expr(p,1);e->argc++;}while(accept(p,TK_COMMA));}expect(p,TK_RBRACE,"expected '}' after struct literal");return e;}
 while(is(p,TK_DOT)&&p->p+1<p->t->n&&p->t->v[p->p+1].kind==TK_IDENT){
   /* fs.* and Enum.Variant stay dotted names; other a.b is field access. */
   if(!strcmp(e->s,"fs")||!strcmp(e->s,"str")||!strcmp(e->s,"net")||find_enum(e->s)){p->p++;char*part=tok_text(p,*cur(p));p->p++;size_t n=strlen(e->s)+strlen(part)+2;char*joined=malloc(n);snprintf(joined,n,"%s.%s",e->s,part);e->s=joined;continue;}
   p->p++;Expr*f=new_expr(EX_FIELD,*cur(p));f->a=e;f->s=tok_text(p,*cur(p));p->p++;e=f;
 }
 if(accept(p,TK_LPAREN)&&e->kind==EX_VAR){e->kind=EX_CALL;e->args=NULL;e->argc=0;if(!is(p,TK_RPAREN)){do{e->args=realloc(e->args,(e->argc+1)*sizeof(Expr*));e->args[e->argc++]=parse_expr(p,1);}while(accept(p,TK_COMMA));}expect(p,TK_RPAREN,"expected ')' after arguments");}
 return e;}if(accept(p,TK_LBRACKET)){Expr*e=new_expr(EX_ARRAY,t);if(!is(p,TK_RBRACKET)){do{e->args=realloc(e->args,(e->argc+1)*sizeof(Expr*));e->args[e->argc++]=parse_expr(p,1);}while(accept(p,TK_COMMA));}expect(p,TK_RBRACKET,"expected ']' after array literal");return e;}if(accept(p,TK_LPAREN)){bool save=p->intmin_ok;p->intmin_ok=false;Expr*e=parse_expr(p,1);p->intmin_ok=save;expect(p,TK_RPAREN,"expected ')' after expression");e->paren=true;return e;}if(is(p,TK_MINUS)||is(p,TK_NOT)||is(p,TK_BIT_NOT)){p->p++;Expr*e=new_expr(EX_UNARY,t);strncpy(e->op,t.kind==TK_MINUS?"-":t.kind==TK_BIT_NOT?"~":"!",3);bool save=p->intmin_ok;p->intmin_ok=(t.kind==TK_MINUS);e->a=parse_expr(p,11);p->intmin_ok=save;if(t.kind==TK_MINUS&&e->a->kind==EX_INT&&e->a->i==LLONG_MIN){e->kind=EX_INT;e->i=LLONG_MIN;e->a=NULL;}return e;}parse_error(p,"expected expression");return new_expr(EX_INT,t);}
static bool tk_is_cmp_kind(TokenKind k){return k==TK_EQ||k==TK_NE||k==TK_LT||k==TK_GT||k==TK_LE||k==TK_GE;}
static Expr*parse_expr(Parser*p,int minp){Expr*left=parse_primary(p);for(;;){if(accept(p,TK_LBRACKET)){Expr*e=new_expr(EX_INDEX,*prev(p));e->a=left;e->b=parse_expr(p,1);expect(p,TK_RBRACKET,"expected ']' after index");left=e;continue;}if(is(p,TK_DOT)&&p->p+1<p->t->n&&p->t->v[p->p+1].kind==TK_IDENT&&left->kind!=EX_VAR){p->p++;Expr*f=new_expr(EX_FIELD,*cur(p));f->a=left;f->s=tok_text(p,*cur(p));p->p++;left=f;continue;}break;}for(;;){Token op=*cur(p);int prec=precedence(op.kind);if(prec<minp||prec==0)break;p->p++;Expr*right=parse_expr(p,prec+1);if(tk_is_cmp_kind(op.kind)&&((left->kind==EX_BINARY&&tk_is_cmp_kind(left->tok.kind)&&!left->paren)||(right->kind==EX_BINARY&&tk_is_cmp_kind(right->tok.kind)&&!right->paren)))parse_error(p,"chained comparison is not supported; use && or parentheses");Expr*e=new_expr(EX_BINARY,op);e->a=left;e->b=right;strncpy(e->op,names[op.kind],3);left=e;}return left;}
static Stmt*parse_statement(Parser*p);
static Stmt*parse_block(Parser*p){Token t=*cur(p);expect(p,TK_LBRACE,"expected '{'");Stmt*b=new_stmt(ST_BLOCK,t);while(!is(p,TK_RBRACE)&&!is(p,TK_EOF)&&!p->failed){if(accept(p,TK_SEMI))continue;Stmt*s=parse_statement(p);if(s){b->items=realloc(b->items,(b->count+1)*sizeof(Stmt*));b->items[b->count++]=s;}else break;}expect(p,TK_RBRACE,"expected '}'");return b;}
static Stmt*parse_statement(Parser*p){Token t=*cur(p);if(is(p,TK_LBRACE))return parse_block(p);if(accept_word(p,"let")||accept_word(p,"var")){bool mut=(p->src[t.start]=='v');Stmt*s=new_stmt(ST_VAR,t);s->mut=mut;if(!expect(p,TK_IDENT,"expected variable name"))return s;s->name=tok_text(p,*prev(p));if(accept(p,TK_COLON)){if(!expect(p,TK_IDENT,"expected type name"))return s;s->type=tok_text(p,*prev(p));}expect(p,TK_ASSIGN,"expected '=' in variable declaration");s->expr=parse_expr(p,1);accept(p,TK_SEMI);return s;}
 if(accept_word(p,"if")){Stmt*s=new_stmt(ST_IF,t);s->condition=parse_expr(p,1);s->then_branch=parse_block(p);if(accept_word(p,"else")){if(word(p,"if"))s->else_branch=parse_statement(p);else s->else_branch=parse_block(p);}else if(accept_word(p,"elif")){Stmt*sub=new_stmt(ST_IF,t);sub->condition=parse_expr(p,1);sub->then_branch=parse_block(p);/* chain: reuse statement parser via a synthetic else-if */if(accept_word(p,"else")){if(word(p,"if"))sub->else_branch=parse_statement(p);else sub->else_branch=parse_block(p);}else if(word(p,"elif")){/* second elif: parse as nested if statement by rewinding one token is not possible; handle by loop below */while(accept_word(p,"elif")){Stmt*nx=new_stmt(ST_IF,t);nx->condition=parse_expr(p,1);nx->then_branch=parse_block(p);sub->else_branch=nx;sub=nx;}if(accept_word(p,"else")){if(word(p,"if"))sub->else_branch=parse_statement(p);else sub->else_branch=parse_block(p);}}s->else_branch=sub;}return s;}
 if(accept_word(p,"while")){Stmt*s=new_stmt(ST_WHILE,t);s->condition=parse_expr(p,1);s->then_branch=parse_block(p);return s;}
 if(accept_word(p,"for")){Stmt*s=new_stmt(ST_FOR,t);if(!expect(p,TK_IDENT,"expected loop variable name"))return s;s->name=tok_text(p,*prev(p));if(!accept_word(p,"in")){parse_error(p,"expected 'in' after loop variable");return s;}s->condition=parse_expr(p,1);if(is(p,TK_DOTDOT)||is(p,TK_DOTDOTEQ)){s->inclusive=is(p,TK_DOTDOTEQ);p->p++;s->type="range";s->expr=parse_expr(p,1);if(accept_word(p,"step"))s->step=parse_expr(p,1);}else s->type="array";s->then_branch=parse_block(p);return s;}
 if(accept_word(p,"break")||accept_word(p,"brk")){accept(p,TK_SEMI);return new_stmt(ST_BREAK,t);}if(accept_word(p,"continue")||accept_word(p,"cnt")){accept(p,TK_SEMI);return new_stmt(ST_CONTINUE,t);}if(accept_word(p,"return")){Stmt*s=new_stmt(ST_RETURN,t);if(!is(p,TK_RBRACE)&&!is(p,TK_EOF)&&!is(p,TK_SEMI))s->expr=parse_expr(p,1);accept(p,TK_SEMI);return s;}
 if(accept_word(p,"match")||accept_word(p,"mtc")){Stmt*s=new_stmt(ST_MATCH,t);s->condition=parse_expr(p,1);expect(p,TK_LBRACE,"expected '{' after match value");while(!is(p,TK_RBRACE)&&!is(p,TK_EOF)&&!p->failed){if(accept(p,TK_SEMI)||accept(p,TK_COMMA))continue;Stmt*arm=new_stmt(ST_BLOCK,*cur(p));if(word(p,"_")){p->p++;arm->name=malloc(2);strcpy(arm->name,"_");}else{if(!expect(p,TK_IDENT,"expected match variant or _"))break;arm->name=tok_text(p,*prev(p));}if(accept(p,TK_LPAREN)){if(!expect(p,TK_IDENT,"expected payload binding name"))break;arm->type=tok_text(p,*prev(p));expect(p,TK_RPAREN,"expected ')' after payload binding");}expect(p,TK_FATARROW,"expected '=>' after match pattern");arm->then_branch=parse_block(p);s->items=realloc(s->items,(s->count+1)*sizeof(Stmt*));s->items[s->count++]=arm;}expect(p,TK_RBRACE,"expected '}' after match");return s;}
 if(is(p,TK_IDENT)&&p->p+4<p->t->n&&p->t->v[p->p+1].kind==TK_DOT&&p->t->v[p->p+2].kind==TK_IDENT&&p->t->v[p->p+3].kind==TK_LBRACKET){
  Stmt*s=new_stmt(ST_INDEX_ASSIGN,t);s->name=tok_text(p,t);s->type=tok_text(p,p->t->v[p->p+2]);
  Token field_tok=p->t->v[p->p+2],bracket_tok=p->t->v[p->p+3];
  p->p+=4;s->condition=parse_expr(p,1);expect(p,TK_RBRACKET,"expected ']' after index");
  if(is_compound_assign(cur(p)->kind)){Token op=*cur(p);s->expr=compound_rhs(p,op,index_expr(field_expr(p,var_expr(p,t),field_tok),bracket_tok,s->condition));}
  else{expect(p,TK_ASSIGN,"expected '=' in index assignment");s->expr=parse_expr(p,1);}
  accept(p,TK_SEMI);return s;
 }
 if(is(p,TK_IDENT)&&p->p+3<p->t->n&&p->t->v[p->p+1].kind==TK_DOT&&p->t->v[p->p+2].kind==TK_IDENT&&(p->t->v[p->p+3].kind==TK_ASSIGN||is_compound_assign(p->t->v[p->p+3].kind))){
  Stmt*s=new_stmt(ST_FIELD_ASSIGN,t);s->name=tok_text(p,t);s->type=tok_text(p,p->t->v[p->p+2]);
  Token field_tok=p->t->v[p->p+2],op=p->t->v[p->p+3];
  if(op.kind==TK_ASSIGN){p->p+=4;s->expr=parse_expr(p,1);}
  else{p->p+=3;s->expr=compound_rhs(p,op,field_expr(p,var_expr(p,t),field_tok));}
  accept(p,TK_SEMI);return s;
 }
 if(is(p,TK_IDENT)&&p->p+1<p->t->n&&p->t->v[p->p+1].kind==TK_LBRACKET){
  size_t scan=p->p+1;int bd=0;while(scan<p->t->n){if(p->t->v[scan].kind==TK_LBRACKET)bd++;if(p->t->v[scan].kind==TK_RBRACKET){bd--;if(!bd)break;}scan++;}
  if(scan+3<p->t->n&&p->t->v[scan+1].kind==TK_DOT&&p->t->v[scan+2].kind==TK_IDENT&&(p->t->v[scan+3].kind==TK_ASSIGN||is_compound_assign(p->t->v[scan+3].kind))){
   Stmt*s=new_stmt(ST_INDEX_FIELD_ASSIGN,t);s->name=tok_text(p,t);s->type=tok_text(p,p->t->v[scan+2]);
   Token bracket_tok=p->t->v[p->p+1],field_tok=p->t->v[scan+2],op=p->t->v[scan+3];
   p->p+=2;s->condition=parse_expr(p,1);expect(p,TK_RBRACKET,"expected ']' after index");p->p+=2;
   if(op.kind==TK_ASSIGN){expect(p,TK_ASSIGN,"expected '=' in index field assignment");s->expr=parse_expr(p,1);}
   else s->expr=compound_rhs(p,op,field_expr(p,index_expr(var_expr(p,t),bracket_tok,s->condition),field_tok));
   accept(p,TK_SEMI);return s;
  }
 }
 if(is(p,TK_IDENT)&&p->p+1<p->t->n&&p->t->v[p->p+1].kind==TK_LBRACKET){
  Stmt*s=new_stmt(ST_INDEX_ASSIGN,t);s->name=tok_text(p,t);Token bracket_tok=p->t->v[p->p+1];
  p->p+=2;s->condition=parse_expr(p,1);expect(p,TK_RBRACKET,"expected ']' after index");
  if(is_compound_assign(cur(p)->kind)){Token op=*cur(p);s->expr=compound_rhs(p,op,index_expr(var_expr(p,t),bracket_tok,s->condition));}
  else{expect(p,TK_ASSIGN,"expected '=' in index assignment");s->expr=parse_expr(p,1);}
  accept(p,TK_SEMI);return s;
 }
 if(is(p,TK_IDENT)&&p->p+1<p->t->n&&(p->t->v[p->p+1].kind==TK_ASSIGN||is_compound_assign(p->t->v[p->p+1].kind))){
  Stmt*s=new_stmt(ST_ASSIGN,t);s->name=tok_text(p,t);Token op=p->t->v[p->p+1];
  if(op.kind==TK_ASSIGN){p->p+=2;s->expr=parse_expr(p,1);}
  else{p->p+=1;s->expr=compound_rhs(p,op,var_expr(p,t));}
  accept(p,TK_SEMI);return s;
 }
 Stmt*s=new_stmt(ST_EXPR,t);s->expr=parse_expr(p,1);accept(p,TK_SEMI);return s;}
typedef struct Import{char*path;Token tok;struct Import*next;}Import;
static Import*current_imports=NULL;
static Function*parse_program(Parser*p){current_imports=NULL;Function*head=NULL,**tail=&head;while(!is(p,TK_EOF)&&!p->failed){if(accept(p,TK_HASH)){unsigned ln=prev(p)->line;while(!is(p,TK_EOF)&&cur(p)->line==ln)p->p++;continue;}if(accept_word(p,"use")){Token ut=*prev(p);if(!is(p,TK_STRING)){parse_error(p,"expected module path string after use");break;}Token st=*cur(p);p->p++;Import*im=calloc(1,sizeof(*im));im->tok=ut;im->path=malloc(st.length>1?st.length-1:1);if(st.length>=2){memcpy(im->path,p->src+st.start+1,st.length-2);im->path[st.length-2]=0;}else im->path[0]=0;Import**tail=&current_imports;while(*tail)tail=&(*tail)->next;*tail=im;accept(p,TK_SEMI);continue;}Token t=*cur(p);
if(accept_word(p,"const")){if(!expect(p,TK_IDENT,"expected constant name"))break;ConstDecl*d=calloc(1,sizeof(*d));d->name=tok_text(p,*prev(p));if(accept(p,TK_COLON)){if(!expect(p,TK_IDENT,"expected constant type"))break;d->type=tok_text(p,*prev(p));}expect(p,TK_ASSIGN,"expected = in constant declaration");d->expr=parse_expr(p,1);accept(p,TK_SEMI);ConstDecl**dt=&const_decls;while(*dt)dt=&(*dt)->next;*dt=d;continue;}
if(accept_word(p,"struct")){if(!expect(p,TK_IDENT,"expected struct name"))break;StructDecl*d=calloc(1,sizeof(*d));d->name=tok_text(p,*prev(p));expect(p,TK_LBRACE,"expected '{' after struct name");while(!is(p,TK_RBRACE)&&!is(p,TK_EOF)&&!p->failed){if(accept(p,TK_COMMA)||accept(p,TK_SEMI))continue;if(!expect(p,TK_IDENT,"expected field name"))break;d->fields=realloc(d->fields,(d->count+1)*sizeof(char*));d->types=realloc(d->types,(d->count+1)*sizeof(char*));d->fields[d->count]=tok_text(p,*prev(p));expect(p,TK_COLON,"expected ':' after field name");if(!expect(p,TK_IDENT,"expected field type"))break;d->types[d->count]=tok_text(p,*prev(p));d->count++;accept(p,TK_COMMA);}expect(p,TK_RBRACE,"expected '}' after struct");StructDecl**dt=&struct_decls;while(*dt)dt=&(*dt)->next;*dt=d;continue;}
if(accept_word(p,"enum")){if(!expect(p,TK_IDENT,"expected enum name"))break;EnumDecl*d=calloc(1,sizeof(*d));d->name=tok_text(p,*prev(p));expect(p,TK_LBRACE,"expected '{' after enum name");while(!is(p,TK_RBRACE)&&!is(p,TK_EOF)&&!p->failed){if(accept(p,TK_COMMA)||accept(p,TK_SEMI))continue;if(!expect(p,TK_IDENT,"expected variant name"))break;d->variants=realloc(d->variants,(d->count+1)*sizeof(char*));d->payloads=realloc(d->payloads,(d->count+1)*sizeof(char*));d->variants[d->count]=tok_text(p,*prev(p));d->payloads[d->count]=NULL;if(accept(p,TK_LPAREN)){if(!expect(p,TK_IDENT,"expected payload type"))break;d->payloads[d->count]=tok_text(p,*prev(p));expect(p,TK_RPAREN,"expected ')' after payload type");}d->count++;accept(p,TK_COMMA);}expect(p,TK_RBRACE,"expected '}' after enum");EnumDecl**dt=&enum_decls;while(*dt)dt=&(*dt)->next;*dt=d;continue;}
if(!accept_word(p,"fn")){parse_error(p,"expected function, struct, or enum declaration");break;}if(!expect(p,TK_IDENT,"expected function name"))break;Function*f=calloc(1,sizeof(*f));f->name=tok_text(p,*prev(p));if(is(p,TK_LT)){while(!is(p,TK_GT)&&!is(p,TK_EOF))p->p++;accept(p,TK_GT);}expect(p,TK_LPAREN,"expected '(' after function name");if(!is(p,TK_RPAREN)){do{bool mut=accept_word(p,"var");if(!expect(p,TK_IDENT,"expected parameter name"))break;f->params=realloc(f->params,(f->param_count+1)*sizeof(char*));f->types=realloc(f->types,(f->param_count+1)*sizeof(char*));f->muts=realloc(f->muts,(f->param_count+1)*sizeof(bool));f->params[f->param_count]=tok_text(p,*prev(p));f->types[f->param_count]=NULL;f->muts[f->param_count]=mut;if(accept(p,TK_COLON)){if(!expect(p,TK_IDENT,"expected parameter type"))break;f->types[f->param_count]=tok_text(p,*prev(p));}f->param_count++;}while(accept(p,TK_COMMA));}expect(p,TK_RPAREN,"expected ')' after parameters");if(accept(p,TK_ARROW)){if(!expect(p,TK_IDENT,"expected return type"))break;f->return_type=tok_text(p,*prev(p));}if(accept(p,TK_SEMI)){f->body=NULL;}else f->body=parse_block(p);*tail=f;tail=&f->next;(void)t;}return head;}

typedef enum{V_INT,V_FLOAT,V_STRING,V_BOOL,V_VOID,V_ARRAY,V_STRUCT,V_ENUM} ValueKind;typedef struct Value Value;struct Value{ValueKind kind;long long i;double f;char*s;Value*items;size_t len;size_t cap;};
typedef struct Var{char*name;Value value;bool mut;char*type;struct Var*next;}Var;
typedef struct Env{Var*vars;struct Env*parent;}Env;
typedef struct{bool returned;Value value;bool failed;bool broke;bool continued;}Exec;
static char *copy_string(const char *s){size_t n=strlen(s?s:" ");char *p=malloc(n+1);if(!p)exit(2);memcpy(p,s?s:"",n+1);return p;}
static Value vint(long long x){Value v={V_INT,x,0,NULL,NULL,0,0};return v;}static Value vfloat(double x){Value v={V_FLOAT,0,x,NULL,NULL,0,0};return v;}static Value vbool(bool x){Value v={V_BOOL,x?1:0,0,NULL,NULL,0,0};return v;}static Value vstr(const char*s){Value v={V_STRING,0,0,copy_string(s?s:""),NULL,0,0};return v;}static Value vvoid(void){Value v={0};v.kind=V_VOID;return v;}
static bool runtime_failed=false;

static void runtime_error(Token t,const char*m){fprintf(stderr,"TK-R001: %u:%u: %s\n",t.line,t.col,m);runtime_failed=true;}
/* Narrow integer types are range-checked on declaration, assignment,
 * parameter binding, struct field store and return: storing a value
 * outside i8/i16/i32/u8/u16/u32 is a runtime integer-overflow error,
 * never a silent wrap or widening. i64/u64/int are unchecked here
 * (arithmetic itself already traps on 64-bit overflow). */
static bool narrow_range(const char*t,long long*v,long long*lo,long long*hi){if(!t)return false;if(!strcmp(t,"i8")){*lo=-128;*hi=127;}else if(!strcmp(t,"i16")){*lo=-32768;*hi=32767;}else if(!strcmp(t,"i32")){*lo=-2147483647LL-1;*hi=2147483647LL;}else if(!strcmp(t,"u8")){*lo=0;*hi=255;}else if(!strcmp(t,"u16")){*lo=0;*hi=65535;}else if(!strcmp(t,"u32")){*lo=0;*hi=4294967295LL;}else return false;(void)v;return true;}
static bool narrow_ok(const char*t,long long v){long long lo,hi;return !narrow_range(t,&v,&lo,&hi)||(v>=lo&&v<=hi);}
static Value narrow_check(Token at,const char*t,Value v){if((v.kind==V_INT||v.kind==V_BOOL)&&!narrow_ok(t,v.i)){runtime_error(at,"integer overflow");return vvoid();}return v;}
static Var*find_var(Env*e,const char*n){for(Env*x=e;x;x=x->parent)for(Var*v=x->vars;v;v=v->next)if(!strcmp(v->name,n))return v;return NULL;}
static bool truth(Value v){if(v.kind==V_BOOL||v.kind==V_INT)return v.i!=0;if(v.kind==V_FLOAT)return v.f!=0;if(v.kind==V_STRING)return v.s&&v.s[0];return false;}
static double number(Value v){return v.kind==V_FLOAT?v.f:(double)v.i;}
static void print_value(Value v){switch(v.kind){case V_INT:printf("%lld",v.i);break;case V_FLOAT:printf("%.15g",v.f);break;case V_STRING:printf("%s",v.s?v.s:"");break;case V_BOOL:printf(v.i?"true":"false");break;case V_ARRAY:putchar('[');for(size_t i=0;i<v.len;i++){if(i)printf(", ");print_value(v.items[i]);}putchar(']');break;case V_STRUCT:{StructDecl*d=find_struct(v.s?v.s:"");printf("%s{",v.s?v.s:"?");for(size_t i=0;i<v.len;i++){if(i)printf(", ");if(d&&i<d->count)printf("%s: ",d->fields[i]);print_value(v.items[i]);}putchar('}');break;}case V_ENUM:{EnumDecl*d=find_enum(v.s?v.s:"");const char*vn=(d&&v.i>=0&&(size_t)v.i<d->count)?d->variants[v.i]:"?";printf("%s.%s",v.s?v.s:"?",vn);if(v.len){putchar('(');print_value(v.items[0]);putchar(')');}break;}case V_VOID:break;}}
static Function*functions;
static Value eval(Expr*e,Env*env,int depth);
static Exec exec_stmt(Stmt*s,Env*env,int depth);

static bool valid_utf8(const unsigned char*s,size_t n){size_t i=0;while(i<n){unsigned char c=s[i];if(c==0)return false;if(c<0x80){i++;continue;}size_t extra;unsigned long cp;if((c&0xE0)==0xC0){extra=1;cp=c&0x1F;if(cp<2)return false;}else if((c&0xF0)==0xE0){extra=2;cp=c&0x0F;}else if((c&0xF8)==0xF0){extra=3;cp=c&0x07;if(cp>4)return false;}else return false;if(i+extra>=n)return false;for(size_t j=1;j<=extra;j++){unsigned char q=s[i+j];if((q&0xC0)!=0x80)return false;cp=(cp<<6)|(q&0x3F);}if(extra==2&&(cp<0x800||(cp>=0xD800&&cp<=0xDFFF)))return false;if(extra==3&&(cp<0x10000||cp>0x10FFFF))return false;i+=extra+1;}return true;}
static Value fs_read_text(const char*path,Token at){FILE*f=fopen(path,"rb");if(!f){runtime_error(at,"cannot read file");return vvoid();}size_t cap=4096,len=0;char*b=malloc(cap);if(!b){fclose(f);runtime_error(at,"out of memory");return vvoid();}for(;;){if(len+2048+1>cap){cap*=2;char*nb=realloc(b,cap);if(!nb){free(b);fclose(f);runtime_error(at,"out of memory");return vvoid();}b=nb;}size_t got=fread(b+len,1,2048,f);len+=got;if(got<2048){if(ferror(f)){free(b);fclose(f);runtime_error(at,"cannot read file");return vvoid();}break;}}fclose(f);b[len]=0;if(!valid_utf8((const unsigned char*)b,len)){free(b);runtime_error(at,"file is not valid UTF-8 text");return vvoid();}Value v={V_STRING,0,0,b,NULL,0,0};return v;}
static Value fs_write_text(const char*path,const char*text,Token at){FILE*f=fopen(path,"wb");if(!f){runtime_error(at,"cannot write file");return vvoid();}size_t n=strlen(text);bool ok=fwrite(text,1,n,f)==n;if(fclose(f)!=0)ok=false;if(!ok){runtime_error(at,"cannot write file");return vvoid();}return vbool(true);}
static Value fs_write_bytes(const char*path,Value bytes,Token at){FILE*f=fopen(path,"wb");if(!f){runtime_error(at,"cannot write file");return vvoid();}for(size_t i=0;i<bytes.len;i++){unsigned char c=(unsigned char)(bytes.items[i].i&255);if(fwrite(&c,1,1,f)!=1){fclose(f);runtime_error(at,"cannot write file");return vvoid();}}if(fclose(f)!=0){runtime_error(at,"cannot write file");return vvoid();}return vbool(true);}
static Value fs_read_bytes(const char*path,Token at){FILE*f=fopen(path,"rb");if(!f){runtime_error(at,"cannot read file");return vvoid();}Value v={0};v.kind=V_ARRAY;v.cap=4096;v.items=calloc(v.cap,sizeof(Value));int c;while((c=fgetc(f))!=EOF){if(v.len>=v.cap){v.cap*=2;v.items=realloc(v.items,v.cap*sizeof(Value));}v.items[v.len++]=vint(c);}fclose(f);return v;}
static Value fs_exists(const char*path){FILE*f=fopen(path,"rb");if(!f)return vbool(false);fclose(f);return vbool(true);}
static int tk_prog_argc=0;static char**tk_prog_argv=NULL;
static Value call_function(const char*name,Value*args,size_t argc,Token at,int depth){if(!strcmp(name,"env")){if(argc!=1||args[0].kind!=V_STRING){runtime_error(at,"env expects one string");return vvoid();}const char*v=getenv(args[0].s);return vstr(v?v:"");}if(!strcmp(name,"input")){static char buf[65536];if(!fgets(buf,sizeof(buf),stdin))return vstr("");size_t n=strlen(buf);while(n&&(buf[n-1]=='\n'||buf[n-1]=='\r'))buf[--n]=0;return vstr(buf);}if(!strcmp(name,"some")||!strcmp(name,"ok")){Value v={V_ARRAY,0,0,NULL,malloc(2*sizeof(Value)),2,2};v.items[0]=vint(1);v.items[1]=args[0];return v;}
if(!strcmp(name,"err")){Value v={V_ARRAY,0,0,NULL,malloc(2*sizeof(Value)),2,2};v.items[0]=vint(0);v.items[1]=args[0];return v;}
if(!strcmp(name,"is_some")||!strcmp(name,"is_ok")){return vbool(args[0].items[0].i==1);}
if(!strcmp(name,"is_none")||!strcmp(name,"is_err")){return vbool(args[0].items[0].i==0);}
if(!strcmp(name,"unwrap")||!strcmp(name,"unwrap_err")){return args[0].items[1];}
if(!strcmp(name,"arena_reset")){return vint(1);}if(!strcmp(name,"sys_host")){
#ifdef _WIN32
return vint(1);
#elif defined(__APPLE__)
return vint(2);
#else
return vint(0);
#endif
}if(!strcmp(name,"exec_from")){return vint(127);}if(!strcmp(name,"sys_run")){return vint(127);}if(!strncmp(name,"net.",4)){if(!strcmp(name,"net.read"))return vstr("");return vint(-1);}if(!strcmp(name,"argc")){return vint(tk_prog_argc);}if(!strcmp(name,"argv")){if(argc!=1||args[0].kind!=V_INT||args[0].i<0||args[0].i>=tk_prog_argc){runtime_error(at,"argv index out of bounds");return vvoid();}return vstr(tk_prog_argv[args[0].i]);}if(!strcmp(name,"push")){if(argc!=2||args[0].kind!=V_ARRAY){runtime_error(at,"push expects array and value");return vvoid();}Value v=args[0];if(v.len>=v.cap){v.cap=v.cap?v.cap*2:8;v.items=realloc(v.items,v.cap*sizeof(Value));}v.items[v.len++]=args[1];return v;}if(!strcmp(name,"len")){if(argc!=1||(args[0].kind!=V_ARRAY&&args[0].kind!=V_STRING)){runtime_error(at,"len expects one array or string argument");return vvoid();}return vint((long long)(args[0].kind==V_ARRAY?args[0].len:strlen(args[0].s)));}if(!strncmp(name,"str.",4)){
  if(!strcmp(name,"str.slice")){
    if(argc!=3||args[0].kind!=V_STRING){runtime_error(at,"str.slice expects text, start, end");return vvoid();}
    long long n=(long long)strlen(args[0].s),a=args[1].i,b=args[2].i;
    if(a<0||b<a||b>n){runtime_error(at,"str.slice out of bounds");return vvoid();}
    char*z=malloc((size_t)(b-a)+1);memcpy(z,args[0].s+a,(size_t)(b-a));z[b-a]=0;Value r=vstr(z);free(z);return r;
  }
  if(argc!=2||args[0].kind!=V_STRING||args[1].kind!=V_STRING){runtime_error(at,"str function expects two strings");return vvoid();}
  const char*hay=args[0].s,*needle=args[1].s;size_t hn=strlen(hay),nn=strlen(needle);
  if(!strcmp(name,"str.contains"))return vbool(nn==0||strstr(hay,needle)!=NULL);
  if(!strcmp(name,"str.starts"))return vbool(nn<=hn&&!memcmp(hay,needle,nn));
  if(!strcmp(name,"str.ends"))return vbool(nn<=hn&&!memcmp(hay+hn-nn,needle,nn));
  if(!strcmp(name,"str.find")){const char*f=nn?strstr(hay,needle):hay;return vint(f?(long long)(f-hay):-1);}
  runtime_error(at,"unknown str function");return vvoid();
 }
 if(!strcmp(name,"fs.read")){if(argc!=1||args[0].kind!=V_STRING){runtime_error(at,"fs.read expects one path string");return vvoid();}return fs_read_text(args[0].s,at);}if(!strcmp(name,"fs.make_executable")){return vbool(true);}if(!strcmp(name,"fs.write")){if(argc!=2||args[0].kind!=V_STRING||args[1].kind!=V_STRING){runtime_error(at,"fs.write expects path and text strings");return vvoid();}return fs_write_text(args[0].s,args[1].s,at);}if(!strcmp(name,"fs.exists")){if(argc!=1||args[0].kind!=V_STRING){runtime_error(at,"fs.exists expects one path string");return vvoid();}return fs_exists(args[0].s);}if(!strcmp(name,"fs.write_bytes")){if(argc!=2||args[0].kind!=V_STRING||args[1].kind!=V_ARRAY){runtime_error(at,"fs.write_bytes expects path and byte array");return vvoid();}return fs_write_bytes(args[0].s,args[1],at);}if(!strcmp(name,"fs.read_bytes")){if(argc!=1||args[0].kind!=V_STRING){runtime_error(at,"fs.read_bytes expects one path string");return vvoid();}return fs_read_bytes(args[0].s,at);}if(!strcmp(name,"out")||!strcmp(name,"print")){for(size_t i=0;i<argc;i++){if(i)putchar(' ');print_value(args[i]);}putchar('\n');return vvoid();}Function*f=functions;while(f&&(strcmp(f->name,name)||!f->body))f=f->next;if(!f){runtime_error(at,"unknown function");return vvoid();}if(depth>512){runtime_error(at,"maximum call depth exceeded");return vvoid();}if(argc!=f->param_count){runtime_error(at,"wrong number of function arguments");return vvoid();}Env local={0};for(size_t i=0;i<argc;i++){Var*v=calloc(1,sizeof(*v));v->name=f->params[i];v->value=narrow_check(at,f->types?f->types[i]:NULL,args[i]);v->mut=f->muts&&f->muts[i];v->type=f->types?f->types[i]:NULL;v->next=local.vars;local.vars=v;}Exec r=exec_stmt(f->body,&local,depth+1);return r.returned?narrow_check(at,f->return_type,r.value):vvoid();}
static Value eval(Expr*e,Env*env,int depth){if(!e)return vvoid();switch(e->kind){case EX_INT:return vint(e->i);case EX_FLOAT:return vfloat(e->f);case EX_STRING:return vstr(e->s);case EX_BOOL:return vbool(e->i!=0);case EX_ARRAY:{Value v={0};v.kind=V_ARRAY;v.len=e->argc;v.cap=e->argc?e->argc:1;v.items=calloc(v.cap,sizeof(Value));for(size_t i=0;i<e->argc;i++)v.items[i]=eval(e->args[i],env,depth);return v;}case EX_INDEX:{Value a=eval(e->a,env,depth);Value ix=eval(e->b,env,depth);if(a.kind==V_STRING){size_t n=strlen(a.s);if(ix.i<0||(size_t)ix.i>=n){runtime_error(e->tok,"string index out of bounds");return vvoid();}return vint((unsigned char)a.s[ix.i]);}if(a.kind!=V_ARRAY){runtime_error(e->tok,"indexing requires an array or string");return vvoid();}if(ix.i<0||(size_t)ix.i>=a.len){runtime_error(e->tok,"array index out of bounds");return vvoid();}return a.items[ix.i];}case EX_STRUCT:{StructDecl*d=find_struct(e->s);if(!d){runtime_error(e->tok,"unknown struct");return vvoid();}Value v={0};v.kind=V_STRUCT;v.s=copy_string(e->s);v.len=d->count;v.items=calloc(d->count?d->count:1,sizeof(Value));for(size_t i=0;i<d->count;i++)v.items[i]=vvoid();for(size_t i=0;i<e->argc;i++){int ix=struct_field_index(d,e->names[i]);if(ix<0){runtime_error(e->tok,"unknown struct field");return vvoid();}v.items[ix]=narrow_check(e->tok,d->types[ix],eval(e->args[i],env,depth));}return v;}
case EX_FIELD:{Value a=eval(e->a,env,depth);if(a.kind!=V_STRUCT){runtime_error(e->tok,"field access requires a struct");return vvoid();}StructDecl*d=find_struct(a.s?a.s:"");int ix=d?struct_field_index(d,e->s):-1;if(ix<0||(size_t)ix>=a.len){runtime_error(e->tok,"unknown struct field");return vvoid();}return a.items[ix];}
case EX_VAR:{char*dot=strchr(e->s,'.');if(dot){char save=*dot;*dot=0;EnumDecl*d=find_enum(e->s);int ix=d?enum_variant_index(d,dot+1):-1;*dot=save;if(d&&ix>=0){Value v={0};v.kind=V_ENUM;char*tn=malloc((size_t)(dot-e->s)+1);memcpy(tn,e->s,(size_t)(dot-e->s));tn[dot-e->s]=0;v.s=tn;v.i=ix;return v;}}Var*v=find_var(env,e->s);if(!v){ConstDecl*cd=find_const(e->s);if(cd)return narrow_check(e->tok,cd->type,eval(cd->expr,env,depth));if(!strcmp(e->s,"none")){Value v={V_ARRAY,0,0,NULL,malloc(2*sizeof(Value)),2,2};v.items[0]=vint(0);v.items[1]=vint(0);return v;}runtime_error(e->tok,"unknown variable");return vvoid();}return v->value;}case EX_CALL:{char*dot=strchr(e->s,'.');if(dot){char save=*dot;*dot=0;EnumDecl*d=find_enum(e->s);int ix=d?enum_variant_index(d,dot+1):-1;*dot=save;if(d&&ix>=0){Value v={0};v.kind=V_ENUM;char*tn=malloc((size_t)(dot-e->s)+1);memcpy(tn,e->s,(size_t)(dot-e->s));tn[dot-e->s]=0;v.s=tn;v.i=ix;if(e->argc==1){v.len=1;v.items=calloc(1,sizeof(Value));v.items[0]=eval(e->args[0],env,depth);}return v;}}Value*args=calloc(e->argc?e->argc:1,sizeof(Value));for(size_t i=0;i<e->argc;i++)args[i]=eval(e->args[i],env,depth);if(runtime_failed){free(args);return vvoid();}Value r=call_function(e->s,args,e->argc,e->tok,depth);free(args);return r;}case EX_UNARY:{Value a=eval(e->a,env,depth);if(!strcmp(e->op,"~"))return vint(~a.i);if(!strcmp(e->op,"-")){if(a.kind==V_FLOAT)return vfloat(-a.f);if(a.i==LLONG_MIN){runtime_error(e->tok,"integer overflow");return vvoid();}return vint(-a.i);}return vbool(!truth(a));}case EX_BINARY:{Value a=eval(e->a,env,depth);TokenKind k=e->tok.kind;if(k==TK_AND&&!truth(a))return vbool(false);if(k==TK_OR&&truth(a))return vbool(true);Value b=eval(e->b,env,depth);if(k==TK_PLUS&&a.kind==V_STRING&&b.kind==V_STRING){size_t n=strlen(a.s)+strlen(b.s)+1;char*z=malloc(n);snprintf(z,n,"%s%s",a.s,b.s);Value r=vstr(z);free(z);return r;}if(k==TK_EQ||k==TK_NE){bool eq;if(a.kind==V_STRING&&b.kind==V_STRING)eq=!strcmp(a.s,b.s);else if(a.kind==V_FLOAT||b.kind==V_FLOAT)eq=number(a)==number(b);else eq=a.kind==b.kind&&a.i==b.i;return vbool(k==TK_EQ?eq:!eq);}if(k==TK_AND)return vbool(truth(a)&&truth(b));if(k==TK_OR)return vbool(truth(a)||truth(b));if(k==TK_LT||k==TK_LE||k==TK_GT||k==TK_GE){bool r;if(a.kind==V_FLOAT||b.kind==V_FLOAT){double x=number(a),y=number(b);r=k==TK_LT?x<y:k==TK_LE?x<=y:k==TK_GT?x>y:x>=y;}else{long long x=a.i,y=b.i;r=k==TK_LT?x<y:k==TK_LE?x<=y:k==TK_GT?x>y:x>=y;}return vbool(r);}if(a.kind==V_FLOAT||b.kind==V_FLOAT){double x=number(a),y=number(b);switch(k){case TK_PLUS:return vfloat(x+y);case TK_MINUS:return vfloat(x-y);case TK_STAR:return vfloat(x*y);case TK_SLASH:if(y==0){runtime_error(e->tok,"division by zero");return vvoid();}return vfloat(x/y);default:break;}}else{long long x=a.i,y=b.i;switch(k){case TK_PLUS:{long long r;if(__builtin_add_overflow(x,y,&r)){runtime_error(e->tok,"integer overflow");return vvoid();}return vint(r);}case TK_MINUS:{long long r;if(__builtin_sub_overflow(x,y,&r)){runtime_error(e->tok,"integer overflow");return vvoid();}return vint(r);}case TK_STAR:{long long r;if(__builtin_mul_overflow(x,y,&r)){runtime_error(e->tok,"integer overflow");return vvoid();}return vint(r);}case TK_SLASH:if(!y){runtime_error(e->tok,"division by zero");return vvoid();}if(x==LLONG_MIN&&y==-1){runtime_error(e->tok,"integer overflow");return vvoid();}return vint(x/y);case TK_PERCENT:if(!y){runtime_error(e->tok,"remainder by zero");return vvoid();}if(x==LLONG_MIN&&y==-1){runtime_error(e->tok,"integer overflow");return vvoid();}return vint(x%y);case TK_BIT_AND:return vint(x&y);case TK_BIT_OR:return vint(x|y);case TK_BIT_XOR:return vint(x^y);case TK_SHL:if(y<0||y>63){runtime_error(e->tok,"shift count out of range");return vvoid();}return vint((long long)((unsigned long long)x<<y));case TK_SHR:if(y<0||y>63){runtime_error(e->tok,"shift count out of range");return vvoid();}return vint(x>>y);default:break;}}runtime_error(e->tok,"unsupported operation");return vvoid();}}return vvoid();}
static Exec exec_stmt(Stmt*s,Env*env,int depth){Exec ok={0};if(!s)return ok;switch(s->kind){case ST_BLOCK:{Env local={0};local.parent=env;for(size_t i=0;i<s->count;i++){Exec r=exec_stmt(s->items[i],&local,depth);if(r.returned||r.failed||r.broke||r.continued)return r;}return ok;}case ST_VAR:{if(find_var((Env*)&(Env){.vars=env->vars,.parent=NULL},s->name)){runtime_error(s->tok,"duplicate variable in current scope");ok.failed=true;return ok;}Value v=narrow_check(s->tok,s->type,eval(s->expr,env,depth));Var*x=calloc(1,sizeof(*x));x->name=s->name;x->value=v;x->mut=s->mut;x->type=s->type;x->next=env->vars;env->vars=x;return ok;}case ST_ASSIGN:{Var*v=find_var(env,s->name);if(!v){runtime_error(s->tok,"assignment to unknown variable");ok.failed=true;return ok;}if(!v->mut){runtime_error(s->tok,"cannot assign to immutable variable");ok.failed=true;return ok;}v->value=narrow_check(s->tok,v->type,eval(s->expr,env,depth));return ok;}case ST_INDEX_ASSIGN:{Var*v=find_var(env,s->name);if(s->type){if(!v||v->value.kind!=V_STRUCT){runtime_error(s->tok,"field index assignment requires a struct");ok.failed=true;return ok;}if(!v->mut){runtime_error(s->tok,"cannot assign to immutable variable");ok.failed=true;return ok;}StructDecl*d=find_struct(v->value.s?v->value.s:"");int fi=d?struct_field_index(d,s->type):-1;if(fi<0||v->value.items[fi].kind!=V_ARRAY){runtime_error(s->tok,"field is not an array");ok.failed=true;return ok;}Value ix=eval(s->condition,env,depth);if(ix.i<0||(size_t)ix.i>=v->value.items[fi].len){runtime_error(s->tok,"array index out of bounds");ok.failed=true;return ok;}v->value.items[fi].items[ix.i]=eval(s->expr,env,depth);return ok;}if(!v||v->value.kind!=V_ARRAY){runtime_error(s->tok,"index assignment to non-array");ok.failed=true;return ok;}if(!v->mut){runtime_error(s->tok,"cannot assign to immutable variable");ok.failed=true;return ok;}Value ix=eval(s->condition,env,depth);if(ix.i<0||(size_t)ix.i>=v->value.len){runtime_error(s->tok,"array index out of bounds");ok.failed=true;return ok;}v->value.items[ix.i]=eval(s->expr,env,depth);return ok;}case ST_INDEX_FIELD_ASSIGN:{Var*v=find_var(env,s->name);if(!v||v->value.kind!=V_ARRAY){runtime_error(s->tok,"index field assignment requires an array");ok.failed=true;return ok;}if(!v->mut){runtime_error(s->tok,"cannot assign to immutable variable");ok.failed=true;return ok;}Value ix=eval(s->condition,env,depth);if(ix.i<0||(size_t)ix.i>=v->value.len){runtime_error(s->tok,"array index out of bounds");ok.failed=true;return ok;}Value*el=&v->value.items[ix.i];if(el->kind!=V_STRUCT){runtime_error(s->tok,"index field assignment requires struct elements");ok.failed=true;return ok;}StructDecl*d=find_struct(el->s?el->s:"");int fi=d?struct_field_index(d,s->type):-1;if(fi<0||(size_t)fi>=el->len){runtime_error(s->tok,"unknown struct field");ok.failed=true;return ok;}el->items[fi]=narrow_check(s->tok,d->types[fi],eval(s->expr,env,depth));return ok;}case ST_FIELD_ASSIGN:{Var*v=find_var(env,s->name);if(!v||v->value.kind!=V_STRUCT){runtime_error(s->tok,"field assignment requires a struct variable");ok.failed=true;return ok;}if(!v->mut){runtime_error(s->tok,"cannot assign to immutable variable");ok.failed=true;return ok;}StructDecl*d=find_struct(v->value.s?v->value.s:"");int ix=d?struct_field_index(d,s->type):-1;if(ix<0||(size_t)ix>=v->value.len){runtime_error(s->tok,"unknown struct field");ok.failed=true;return ok;}v->value.items[ix]=narrow_check(s->tok,d->types[ix],eval(s->expr,env,depth));return ok;}
case ST_MATCH:{Value m=eval(s->condition,env,depth);if(runtime_failed){ok.failed=true;return ok;}if(m.kind!=V_ENUM){runtime_error(s->tok,"match requires an enum value");ok.failed=true;return ok;}EnumDecl*d=find_enum(m.s?m.s:"");const char*vn=(d&&m.i>=0&&(size_t)m.i<d->count)?d->variants[m.i]:"";for(size_t i=0;i<s->count;i++){Stmt*arm=s->items[i];if(!strcmp(arm->name,"_")||!strcmp(arm->name,vn)){Env local={0};local.parent=env;if(arm->type){Var*x=calloc(1,sizeof(*x));x->name=arm->type;x->value=m.len?m.items[0]:vvoid();x->mut=false;x->next=local.vars;local.vars=x;}return exec_stmt(arm->then_branch,&local,depth);}}runtime_error(s->tok,"match is not exhaustive");ok.failed=true;return ok;}
case ST_EXPR:(void)eval(s->expr,env,depth);return ok;case ST_IF:if(truth(eval(s->condition,env,depth)))return exec_stmt(s->then_branch,env,depth);else return exec_stmt(s->else_branch,env,depth);case ST_WHILE:while(truth(eval(s->condition,env,depth))){Exec r=exec_stmt(s->then_branch,env,depth);if(r.returned||r.failed)return r;if(r.broke)break;if(runtime_failed){ok.failed=true;return ok;}}return ok;case ST_FOR:{
  if(s->type&&!strcmp(s->type,"array")){
    Value arr=eval(s->condition,env,depth);
    if(runtime_failed){ok.failed=true;return ok;}
    if(arr.kind!=V_ARRAY){runtime_error(s->tok,"for loop requires an array or range");ok.failed=true;return ok;}
    for(size_t idx=0;idx<arr.len;idx++){
      Env local={0};local.parent=env;Var*x=calloc(1,sizeof(*x));x->name=s->name;x->value=arr.items[idx];x->mut=false;x->next=local.vars;local.vars=x;
      Exec r=exec_stmt(s->then_branch,&local,depth);
      if(r.returned||r.failed)return r;
      if(r.broke)break;
      if(runtime_failed){ok.failed=true;return ok;}
    }
    return ok;
  }
  Value start=eval(s->condition,env,depth);
  Value end=eval(s->expr,env,depth);
  Value step=s->step?eval(s->step,env,depth):vint(1);
  if(runtime_failed){ok.failed=true;return ok;}
  if(step.i==0){runtime_error(s->tok,"for loop step cannot be zero");ok.failed=true;return ok;}
  long long i=start.i;
  for(;;){
    bool go=step.i>0?(s->inclusive?i<=end.i:i<end.i):(s->inclusive?i>=end.i:i>end.i);
    if(!go)break;
    Env local={0};local.parent=env;Var*x=calloc(1,sizeof(*x));x->name=s->name;x->value=vint(i);x->mut=false;x->next=local.vars;local.vars=x;
    Exec r=exec_stmt(s->then_branch,&local,depth);
    if(r.returned||r.failed)return r;
    if(r.broke)break;
    if(runtime_failed){ok.failed=true;return ok;}
    if(s->inclusive&&i==end.i)break;
    long long next;
    if(__builtin_add_overflow(i,step.i,&next)){runtime_error(s->tok,"integer overflow in for loop");ok.failed=true;return ok;}
    i=next;
  }
  return ok;
}
case ST_BREAK:ok.broke=true;return ok;case ST_CONTINUE:ok.continued=true;return ok;case ST_RETURN:ok.returned=true;ok.value=s->expr?eval(s->expr,env,depth):vvoid();return ok;}return ok;}

/* v0.3 semantic analysis: conservative static type checker. */
typedef struct TBind { const char *name,*type; bool mut; struct TBind *next; } TBind;
typedef struct TScope { TBind *vars; struct TScope *parent; } TScope;
static bool type_errors=false;
static bool numeric_type(const char*t){return t&&(!strcmp(t,"int")||!strcmp(t,"i8")||!strcmp(t,"i16")||!strcmp(t,"i32")||!strcmp(t,"i64")||!strcmp(t,"u8")||!strcmp(t,"u16")||!strcmp(t,"u32")||!strcmp(t,"u64")||!strcmp(t,"f32")||!strcmp(t,"f64")||!strcmp(t,"float"));}
static bool type_compat(const char*want,const char*got){return !strcmp(want,got)||!strcmp(got,"unknown")||(!strcmp(want,"float")&&!strcmp(got,"int"));}
static const char *canon_type(const char*t){if(!t)return "unknown";if(!strncmp(t,"array",5))return "array";if(t[0]>=65&&t[0]<=90&&!t[1])return "unknown";if(!strcmp(t,"int")||!strcmp(t,"i8")||!strcmp(t,"i16")||!strcmp(t,"i32")||!strcmp(t,"i64")||!strcmp(t,"u8")||!strcmp(t,"u16")||!strcmp(t,"u32")||!strcmp(t,"u64"))return "int";if(!strcmp(t,"float")||!strcmp(t,"f32")||!strcmp(t,"f64"))return "float";if(!strcmp(t,"string")||!strcmp(t,"str"))return "str";if(!strcmp(t,"opt")||!strcmp(t,"res"))return "opt";if(!strcmp(t,"bool")||!strcmp(t,"bol"))return "bool";if(!strcmp(t,"void")||!strcmp(t,"v0d"))return "void";return t;}
static void type_error(Token t,const char*msg,const char*expected,const char*got){fprintf(stderr,"TK-T001: %u:%u: %s (expected %s, got %s)\n",t.line,t.col,msg,expected?expected:"valid type",got?got:"unknown");type_errors=true;}
static TBind *type_find(TScope*s,const char*n){for(;s;s=s->parent)for(TBind*b=s->vars;b;b=b->next)if(!strcmp(b->name,n))return b;return NULL;}
static void type_add(TScope*s,const char*n,const char*t,bool mut){TBind*b=calloc(1,sizeof(*b));b->name=n;b->type=t;b->mut=mut;b->next=s->vars;s->vars=b;}
static const char *type_expr(Expr*e,TScope*scope);
static Function *find_function(const char*n){Function*decl=NULL;for(Function*f=functions;f;f=f->next)if(!strcmp(f->name,n)){if(f->body)return f;decl=f;}return decl;}
static EnumDecl*enum_of_dotted(const char*s,int*ix,char*typebuf,size_t cap){const char*dot=strchr(s,'.');if(!dot)return NULL;size_t n=(size_t)(dot-s);if(n>=cap)return NULL;memcpy(typebuf,s,n);typebuf[n]=0;EnumDecl*d=find_enum(typebuf);if(!d)return NULL;*ix=enum_variant_index(d,dot+1);return d;}
static const char *type_expr(Expr*e,TScope*scope){if(!e)return "void";switch(e->kind){
case EX_STRUCT:{StructDecl*d=find_struct(e->s);if(!d){type_error(e->tok,"unknown struct","declared struct",e->s);return "unknown";}if(e->argc!=d->count)type_error(e->tok,"struct literal must set every field","all fields","different field count");for(size_t i=0;i<e->argc;i++){int ix=struct_field_index(d,e->names[i]);const char*t=type_expr(e->args[i],scope);if(ix<0){type_error(e->args[i]->tok,"unknown struct field","declared field",e->names[i]);continue;}for(size_t j=0;j<i;j++)if(!strcmp(e->names[j],e->names[i]))type_error(e->args[i]->tok,"duplicate struct field","unique field",e->names[i]);const char*want=canon_type(d->types[ix]);if(!type_compat(want,t))type_error(e->args[i]->tok,"struct field type mismatch",want,t);}return d->name;}
case EX_FIELD:{const char*a=type_expr(e->a,scope);StructDecl*d=find_struct(a);if(!d){if(strcmp(a,"unknown"))type_error(e->tok,"field access requires a struct","struct",a);return "unknown";}int ix=struct_field_index(d,e->s);if(ix<0){type_error(e->tok,"unknown struct field","declared field",e->s);return "unknown";}return canon_type(d->types[ix]);}case EX_ARRAY:for(size_t i=0;i<e->argc;i++){const char*t=type_expr(e->args[i],scope);if(strcmp(t,"int")&&strcmp(t,"str")&&strcmp(t,"float")&&strcmp(t,"unknown")&&!find_struct(t)&&!find_enum(t))type_error(e->args[i]->tok,"array elements must be int, float, str, struct or enum","int",t);}return "array";case EX_INDEX:{const char*a=type_expr(e->a,scope);const char*b=type_expr(e->b,scope);if(strcmp(a,"array")&&strcmp(a,"str")&&strcmp(a,"unknown"))type_error(e->a->tok,"indexing requires an array or string","array or str",a);if(strcmp(b,"int")&&strcmp(b,"unknown"))type_error(e->b->tok,"index must be int","int",b);return "unknown";}case EX_INT:return "int";case EX_FLOAT:return "float";case EX_STRING:return "str";case EX_BOOL:return "bool";case EX_VAR:{char tb[128];int vix=-1;EnumDecl*ed=enum_of_dotted(e->s,&vix,tb,sizeof(tb));if(ed){if(vix<0){type_error(e->tok,"unknown enum variant","declared variant",e->s);return "unknown";}if(ed->payloads[vix])type_error(e->tok,"enum variant requires a payload","payload argument",e->s);return ed->name;}if(!strcmp(e->s,"none"))return "opt";TBind*b=type_find(scope,e->s);if(!b){ConstDecl*cd=find_const(e->s);if(cd)return canon_type(cd->type?cd->type:"int");type_error(e->tok,"unknown variable", "declared variable",e->s);return "unknown";}return canon_type(b->type);}case EX_CALL:{char tb[128];int vix=-1;EnumDecl*ed=enum_of_dotted(e->s,&vix,tb,sizeof(tb));if(ed){if(vix<0){type_error(e->tok,"unknown enum variant","declared variant",e->s);return "unknown";}if(!ed->payloads[vix]){type_error(e->tok,"enum variant takes no payload","no arguments",e->s);return ed->name;}if(e->argc!=1)type_error(e->tok,"enum variant expects one payload","1 argument","different argument count");for(size_t i=0;i<e->argc;i++){const char*t=type_expr(e->args[i],scope);const char*want=canon_type(ed->payloads[vix]);if(!type_compat(want,t))type_error(e->args[i]->tok,"enum payload type mismatch",want,t);}return ed->name;}if(!strcmp(e->s,"env")){if(e->argc!=1)type_error(e->tok,"env expects one string","1 argument","different argument count");for(size_t i=0;i<e->argc;i++)type_expr(e->args[i],scope);return "str";}if(!strcmp(e->s,"some")||!strcmp(e->s,"ok")||!strcmp(e->s,"err")){return "opt";}if(!strcmp(e->s,"is_some")||!strcmp(e->s,"is_none")||!strcmp(e->s,"is_ok")||!strcmp(e->s,"is_err")){return "bool";}if(!strcmp(e->s,"unwrap")||!strcmp(e->s,"unwrap_err")){return "int";}if(!strcmp(e->s,"arena_reset")){return "int";}if(!strcmp(e->s,"sys_host")){if(e->argc)type_error(e->tok,"sys_host takes no arguments","0 arguments","arguments");return "int";}if(!strcmp(e->s,"exec_from")){return "int";}if(!strcmp(e->s,"sys_run")){return "int";}if(!strcmp(e->s,"input")){if(e->argc)type_error(e->tok,"input takes no arguments","0 arguments","arguments");return "str";}if(!strcmp(e->s,"argc")){if(e->argc)type_error(e->tok,"argc takes no arguments","0 arguments","arguments");return "int";}if(!strcmp(e->s,"argv")){if(e->argc!=1)type_error(e->tok,"argv expects one index","1 argument","different argument count");for(size_t i=0;i<e->argc;i++)type_expr(e->args[i],scope);return "str";}if(!strcmp(e->s,"push")){if(e->argc!=2)type_error(e->tok,"push expects array and value","2 arguments","different argument count");for(size_t i=0;i<e->argc;i++){const char*t=type_expr(e->args[i],scope);const char*want=i==0?"array":"int";if(i==1&&(!strcmp(t,"str")||!strcmp(t,"float")))continue;if(strcmp(t,want)&&strcmp(t,"unknown"))type_error(e->args[i]->tok,i==0?"push expects an array":"push value must be int, float or str in the current subset",want,t);}return "array";}if(!strcmp(e->s,"len")){if(e->argc!=1)type_error(e->tok,"len expects one array or string argument","1 argument","different argument count");for(size_t i=0;i<e->argc;i++){const char*t=type_expr(e->args[i],scope);if(strcmp(t,"array")&&strcmp(t,"str")&&strcmp(t,"unknown"))type_error(e->args[i]->tok,"len expects an array or string","array or str",t);}return "int";}if(!strncmp(e->s,"str.",4)){
  if(!strcmp(e->s,"str.slice")){
    if(e->argc!=3)type_error(e->tok,"str.slice expects text, start, end","3 arguments","different argument count");
    for(size_t i=0;i<e->argc;i++){const char*t=type_expr(e->args[i],scope);const char*want=i==0?"str":"int";if(strcmp(t,want)&&strcmp(t,"unknown"))type_error(e->args[i]->tok,"str.slice argument type mismatch",want,t);}
    return "str";
  }
  if(strcmp(e->s,"str.contains")&&strcmp(e->s,"str.starts")&&strcmp(e->s,"str.ends")&&strcmp(e->s,"str.find")){type_error(e->tok,"unknown str function","str.slice/contains/starts/ends/find",e->s);return "unknown";}
  if(e->argc!=2)type_error(e->tok,"str function expects two strings","2 arguments","different argument count");
  for(size_t i=0;i<e->argc;i++){const char*t=type_expr(e->args[i],scope);if(strcmp(t,"str")&&strcmp(t,"unknown"))type_error(e->args[i]->tok,"str argument must be str","str",t);}
  return !strcmp(e->s,"str.find")?"int":"bool";
 }
 if(!strncmp(e->s,"net.",4)){for(size_t i=0;i<e->argc;i++)type_expr(e->args[i],scope);return !strcmp(e->s,"net.read")?"str":"int";}if(!strcmp(e->s,"fs.read")||!strcmp(e->s,"fs.exists")||!strcmp(e->s,"fs.read_bytes")){if(e->argc!=1)type_error(e->tok,"file path expected","1 argument","different argument count");for(size_t i=0;i<e->argc;i++){const char*t=type_expr(e->args[i],scope);if(strcmp(t,"str")&&strcmp(t,"unknown"))type_error(e->args[i]->tok,"file path must be str","str",t);}return !strcmp(e->s,"fs.read")?"str":!strcmp(e->s,"fs.read_bytes")?"array":"bool";}if(!strcmp(e->s,"fs.write_bytes")){if(e->argc!=2)type_error(e->tok,"fs.write_bytes expects path and bytes","2 arguments","different argument count");if(e->argc==2){const char*a=type_expr(e->args[0],scope);const char*b=type_expr(e->args[1],scope);if(strcmp(a,"str")&&strcmp(a,"unknown"))type_error(e->args[0]->tok,"file path must be str","str",a);if(strcmp(b,"array")&&strcmp(b,"unknown"))type_error(e->args[1]->tok,"bytes must be array","array",b);}return "bool";}if(!strcmp(e->s,"fs.make_executable")){return "bool";}if(!strcmp(e->s,"fs.write")){if(e->argc!=2)type_error(e->tok,"fs.write expects path and text","2 arguments","different argument count");for(size_t i=0;i<e->argc;i++){const char*t=type_expr(e->args[i],scope);if(strcmp(t,"str")&&strcmp(t,"unknown"))type_error(e->args[i]->tok,"fs.write arguments must be str","str",t);}return "bool";}if(!strcmp(e->s,"out")||!strcmp(e->s,"print")){for(size_t i=0;i<e->argc;i++){const char*t=type_expr(e->args[i],scope);if(!strcmp(t,"void"))type_error(e->args[i]->tok,"void value cannot be printed","value","void");}return "void";}Function*f=find_function(e->s);if(!f){type_error(e->tok,"unknown function","declared function",e->s);return "unknown";}if(e->argc!=f->param_count){type_error(e->tok,"wrong number of arguments","matching argument count","different argument count");}size_t n=e->argc<f->param_count?e->argc:f->param_count;for(size_t i=0;i<n;i++){const char*a=type_expr(e->args[i],scope);const char*p=canon_type(f->types[i]);if(f->types[i]&&strcmp(p,"unknown")&&!type_compat(p,a))type_error(e->args[i]->tok,"argument type mismatch",p,a);}return canon_type(f->return_type?f->return_type:"void");}case EX_UNARY:{const char*a=type_expr(e->a,scope);if(!strcmp(e->op,"~")){if(strcmp(a,"int")&&strcmp(a,"unknown"))type_error(e->tok,"bitwise NOT requires int","int",a);return "int";}if(!strcmp(e->op,"!")){if(strcmp(a,"bool")&&strcmp(a,"unknown"))type_error(e->tok,"logical NOT requires bool","bool",a);return "bool";}if(!numeric_type(a)&&strcmp(a,"unknown"))type_error(e->tok,"unary minus requires a number","numeric",a);return a;}case EX_BINARY:{const char*a=type_expr(e->a,scope),*b=type_expr(e->b,scope);TokenKind k=e->tok.kind;if(k==TK_AND||k==TK_OR){if(strcmp(a,"bool")&&strcmp(a,"unknown"))type_error(e->tok,"logical operator requires bool operands","bool",a);if(strcmp(b,"bool")&&strcmp(b,"unknown"))type_error(e->tok,"logical operator requires bool operands","bool",b);return "bool";}if(k==TK_EQ||k==TK_NE){if(!strcmp(a,"array")||!strcmp(b,"array")||!strcmp(a,"void")||!strcmp(b,"void")||find_struct(a)||find_struct(b)||find_enum(a)||find_enum(b))type_error(e->tok,"equality is not supported for this type; use match for enums","comparable value",!strcmp(a,"array")||!strcmp(a,"void")?a:b);if(strcmp(a,b)&&strcmp(a,"unknown")&&strcmp(b,"unknown")&&!(numeric_type(a)&&numeric_type(b)))type_error(e->tok,"incompatible equality operands",a,b);return "bool";}if(k==TK_LT||k==TK_LE||k==TK_GT||k==TK_GE){if((!numeric_type(a)||!numeric_type(b))&&strcmp(a,"unknown")&&strcmp(b,"unknown"))type_error(e->tok,"comparison requires numeric operands","numeric",!numeric_type(a)?a:b);return "bool";}if(k==TK_PLUS&& !strcmp(a,"str")&&!strcmp(b,"str"))return "str";if(k==TK_BIT_AND||k==TK_BIT_OR||k==TK_BIT_XOR||k==TK_SHL||k==TK_SHR){if((strcmp(a,"int")&&strcmp(a,"unknown"))||(strcmp(b,"int")&&strcmp(b,"unknown")))type_error(e->tok,"bitwise/shift requires integer operands","int",strcmp(a,"int")&&strcmp(a,"unknown")?a:b);return "int";}if(k==TK_PERCENT&&(!strcmp(a,"float")||!strcmp(b,"float"))){type_error(e->tok,"remainder requires integer operands","int",!strcmp(a,"float")?a:b);return "int";}if(!numeric_type(a)&&strcmp(a,"unknown"))type_error(e->tok,"arithmetic requires numbers","numeric",a);if(!numeric_type(b)&&strcmp(b,"unknown"))type_error(e->tok,"arithmetic requires numbers","numeric",b);return (!strcmp(a,"float")||!strcmp(b,"float"))?"float":"int";}}return "unknown";}
static int type_loop_depth=0;
static void type_stmt(Stmt*s,TScope*scope,const char*ret){if(!s)return;switch(s->kind){case ST_BLOCK:{TScope child={0};child.parent=scope;for(size_t i=0;i<s->count;i++)type_stmt(s->items[i],&child,ret);break;}case ST_VAR:{const char*got=type_expr(s->expr,scope);if(!strcmp(got,"void"))type_error(s->tok,"void value cannot be stored","value","void");const char*decl=s->type?canon_type(s->type):got;if(s->type&&!type_compat(decl,got)&&!(!strcmp(decl,"str")&&!strcmp(got,"int")))type_error(s->tok,"initializer type mismatch",decl,got);if(type_find(&(TScope){.vars=scope->vars,.parent=NULL},s->name))type_error(s->tok,"duplicate variable","unique name",s->name);else type_add(scope,s->name,decl,s->mut);break;}case ST_ASSIGN:{TBind*b=type_find(scope,s->name);const char*got=type_expr(s->expr,scope);if(!strcmp(got,"void"))type_error(s->tok,"void value cannot be assigned","value","void");if(!b)type_error(s->tok,"assignment to unknown variable","declared variable",s->name);else{if(!b->mut)type_error(s->tok,"cannot assign to immutable variable","mutable variable",s->name);if(!type_compat(canon_type(b->type),got))type_error(s->tok,"assignment type mismatch",b->type,got);}break;}case ST_EXPR:if(s->expr&&s->expr->kind==EX_CALL&&!strcmp(s->expr->s,"push"))type_error(s->tok,"push returns a new array; assign it","assignment","bare push");type_expr(s->expr,scope);break;case ST_IF:{const char*c=type_expr(s->condition,scope);if(strcmp(c,"bool")&&strcmp(c,"unknown"))type_error(s->tok,"if condition must be bool","bool",c);type_stmt(s->then_branch,scope,ret);type_stmt(s->else_branch,scope,ret);break;}case ST_WHILE:{const char*c=type_expr(s->condition,scope);if(strcmp(c,"bool")&&strcmp(c,"unknown"))type_error(s->tok,"while condition must be bool","bool",c);type_loop_depth++;type_stmt(s->then_branch,scope,ret);type_loop_depth--;break;}case ST_FOR:{
  if(s->type&&!strcmp(s->type,"array")){
    const char*a=type_expr(s->condition,scope);
    if(strcmp(a,"array")&&strcmp(a,"unknown"))type_error(s->tok,"for loop requires an array or range","array",a);
  }else{
    const char*a=type_expr(s->condition,scope);
    const char*b=type_expr(s->expr,scope);
    if(strcmp(a,"int")&&strcmp(a,"unknown"))type_error(s->condition->tok,"for range start must be int","int",a);
    if(strcmp(b,"int")&&strcmp(b,"unknown"))type_error(s->expr->tok,"for range end must be int","int",b);
    if(s->step){const char*st=type_expr(s->step,scope);if(strcmp(st,"int")&&strcmp(st,"unknown"))type_error(s->step->tok,"for step must be int","int",st);}
  }
  TScope child={0};child.parent=scope;type_add(&child,s->name,"int",false);
  type_loop_depth++;type_stmt(s->then_branch,&child,ret);type_loop_depth--;
  break;
}
case ST_BREAK:if(!type_loop_depth)type_error(s->tok,"break outside loop","loop","break");break;case ST_CONTINUE:if(!type_loop_depth)type_error(s->tok,"continue outside loop","loop","continue");break;case ST_INDEX_ASSIGN:{TBind*b=type_find(scope,s->name);const char*ix=type_expr(s->condition,scope);const char*val=type_expr(s->expr,scope);if(!b)type_error(s->tok,"index assignment to unknown variable","declared variable",s->name);else{if(!b->mut)type_error(s->tok,"cannot assign to immutable variable","mutable variable",s->name);if(s->type){StructDecl*d=find_struct(canon_type(b->type));int fi=d?struct_field_index(d,s->type):-1;if(fi<0||strcmp(canon_type(d->types[fi]),"array"))type_error(s->tok,"field index assignment requires an array field","array field",s->type);}else if(strcmp(canon_type(b->type),"array"))type_error(s->tok,"index assignment requires an array","array",canon_type(b->type));}if(strcmp(ix,"int")&&strcmp(ix,"unknown"))type_error(s->condition->tok,"array index must be int","int",ix);if(strcmp(val,"int")&&strcmp(val,"str")&&strcmp(val,"float")&&strcmp(val,"unknown")&&!find_struct(val)&&!find_enum(val))type_error(s->expr->tok,"array elements must be int, float, str, struct or enum","int",val);break;}case ST_INDEX_FIELD_ASSIGN:{TBind*b=type_find(scope,s->name);const char*ix=type_expr(s->condition,scope);type_expr(s->expr,scope);if(!b)type_error(s->tok,"index field assignment to unknown variable","declared variable",s->name);else{if(!b->mut)type_error(s->tok,"cannot assign to immutable variable","mutable variable",s->name);if(strcmp(canon_type(b->type),"array"))type_error(s->tok,"index field assignment requires an array","array",canon_type(b->type));}if(strcmp(ix,"int")&&strcmp(ix,"unknown"))type_error(s->condition->tok,"array index must be int","int",ix);break;}case ST_FIELD_ASSIGN:{TBind*b=type_find(scope,s->name);const char*got=type_expr(s->expr,scope);if(!b){type_error(s->tok,"field assignment to unknown variable","declared variable",s->name);break;}if(!b->mut)type_error(s->tok,"cannot assign to immutable variable","mutable variable",s->name);StructDecl*d=find_struct(canon_type(b->type));if(!d){type_error(s->tok,"field assignment requires a struct","struct",canon_type(b->type));break;}int ix=struct_field_index(d,s->type);if(ix<0){type_error(s->tok,"unknown struct field","declared field",s->type);break;}const char*want=canon_type(d->types[ix]);if(!type_compat(want,got))type_error(s->tok,"field assignment type mismatch",want,got);break;}
case ST_MATCH:{const char*m=type_expr(s->condition,scope);EnumDecl*d=find_enum(m);if(!d){if(strcmp(m,"unknown"))type_error(s->tok,"match requires an enum value","enum",m);for(size_t i=0;i<s->count;i++)type_stmt(s->items[i]->then_branch,scope,ret);break;}bool wild=false;bool*seen=calloc(d->count?d->count:1,sizeof(bool));for(size_t i=0;i<s->count;i++){Stmt*arm=s->items[i];TScope child={0};child.parent=scope;if(!strcmp(arm->name,"_")){if(wild)type_error(arm->tok,"duplicate match wildcard","one _ arm","_");wild=true;if(arm->type)type_error(arm->tok,"wildcard arm cannot bind a payload","no binding",arm->type);}else{int ix=enum_variant_index(d,arm->name);if(ix<0){type_error(arm->tok,"unknown enum variant in match","declared variant",arm->name);}else{if(seen[ix])type_error(arm->tok,"duplicate match arm","unique variant",arm->name);seen[ix]=true;if(d->payloads[ix]&&!arm->type)type_error(arm->tok,"match arm must bind the payload","binding name",arm->name);if(!d->payloads[ix]&&arm->type)type_error(arm->tok,"variant has no payload to bind","no binding",arm->name);if(arm->type)type_add(&child,arm->type,canon_type(d->payloads[ix]),false);}}type_stmt(arm->then_branch,&child,ret);}if(!wild){for(size_t i=0;i<d->count;i++)if(!seen[i])type_error(s->tok,"match is not exhaustive","every variant or _",d->variants[i]);}break;}
case ST_RETURN:{const char*got=s->expr?type_expr(s->expr,scope):"void";if(strcmp(ret,"unknown")&&!type_compat(ret,got)&&!(!strcmp(ret,"str")&&!strcmp(got,"int")))type_error(s->tok,"return type mismatch",ret,got);break;}}}
static bool stmt_returns(Stmt*s){if(!s)return false;if(s->kind==ST_RETURN)return true;if(s->kind==ST_BLOCK){for(size_t i=0;i<s->count;i++)if(stmt_returns(s->items[i]))return true;return false;}if(s->kind==ST_IF)return s->else_branch&&stmt_returns(s->then_branch)&&stmt_returns(s->else_branch);if(s->kind==ST_MATCH){if(!s->count)return false;for(size_t i=0;i<s->count;i++)if(!stmt_returns(s->items[i]->then_branch))return false;return true;}return false;}
static bool type_check_program(void){type_errors=false;type_loop_depth=0;
for(ConstDecl*d=const_decls;d;d=d->next){for(ConstDecl*g=d->next;g;g=g->next)if(!strcmp(d->name,g->name))type_error((Token){0},"duplicate constant","unique name",g->name);TScope cs={0};const char*t=type_expr(d->expr,&cs);if(d->type&&!type_compat(canon_type(d->type),t))type_error((Token){0},"constant type mismatch",canon_type(d->type),t);if(!d->type)d->type=(char*)t;}
for(StructDecl*d=struct_decls;d;d=d->next){for(StructDecl*g=d->next;g;g=g->next)if(!strcmp(d->name,g->name))type_error((Token){0},"duplicate struct","unique type name",g->name);if(find_enum(d->name))type_error((Token){0},"type name used by both struct and enum","unique type name",d->name);for(size_t i=0;i<d->count;i++)for(size_t j=i+1;j<d->count;j++)if(!strcmp(d->fields[i],d->fields[j]))type_error((Token){0},"duplicate struct field","unique field",d->fields[j]);}
for(EnumDecl*d=enum_decls;d;d=d->next){for(EnumDecl*g=d->next;g;g=g->next)if(!strcmp(d->name,g->name))type_error((Token){0},"duplicate enum","unique type name",g->name);for(size_t i=0;i<d->count;i++)for(size_t j=i+1;j<d->count;j++)if(!strcmp(d->variants[i],d->variants[j]))type_error((Token){0},"duplicate enum variant","unique variant",d->variants[j]);}for(Function*f=functions;f;f=f->next){if(!strcmp(f->name,"out")||!strcmp(f->name,"print")||!strcmp(f->name,"len")||!strcmp(f->name,"push"))type_error(f->body->tok,"function name is reserved for a builtin","different function name",f->name);for(size_t i=0;i<f->param_count;i++)for(size_t j=i+1;j<f->param_count;j++)if(!strcmp(f->params[i],f->params[j]))type_error(f->body->tok,"duplicate parameter","unique parameter name",f->params[j]);if(!strcmp(f->name,"main")){if(f->param_count)type_error(f->body->tok,"main cannot take parameters","fn main()","parameters");const char*mrt=canon_type(f->return_type?f->return_type:"void");if(strcmp(mrt,"int")&&strcmp(mrt,"void"))type_error(f->body->tok,"main must return int or void","i32",mrt);}for(Function*g=f->next;g;g=g->next)if(!strcmp(f->name,g->name)&&f->body&&g->body)type_error(g->body->tok,"duplicate function","unique function name",g->name);if(!f->body)continue;TScope scope={0};for(size_t i=0;i<f->param_count;i++)type_add(&scope,f->params[i],f->types[i]?canon_type(f->types[i]):"unknown",f->muts&&f->muts[i]);type_stmt(f->body,&scope,canon_type(f->return_type?f->return_type:"void"));if(strcmp(canon_type(f->return_type?f->return_type:"void"),"void")&&!stmt_returns(f->body))type_error(f->body->tok,"missing return","return on all paths",f->name);}return !type_errors;}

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
    if(!strcmp(t,"array"))return "TkArray";
    if(!strcmp(t,"void")||!strcmp(t,"unknown"))return "void";
    if(find_struct(t)||find_enum(t)){char*b=malloc(strlen(t)+16);sprintf(b,"%s_%s",find_struct(t)?"TkStruct":"TkEnum",t);return b;}
    return NULL;
}
static void c_string(FILE*out,const char*s){
    fputc('"',out);
    for(const unsigned char*p=(const unsigned char*)(s?s:"");*p;p++){
        switch(*p){case '\\':fputs("\\\\",out);break;case '"':fputs("\\\"",out);break;case '\n':fputs("\\n",out);break;case '\r':fputs("\\r",out);break;case '\t':fputs("\\t",out);break;default:if(*p<32||*p>=127)fprintf(out,"\\%03o",*p);else fputc(*p,out);}
    }
    fputc('"',out);
}
static bool c_range_open(FILE*out,const char*t){long long lo,hi,v=0;if(!narrow_range(t,&v,&lo,&hi))return false;fprintf(out,"tk_range_i64(");(void)lo;(void)hi;return true;}
static void c_range_close(FILE*out,const char*t){long long lo,hi,v=0;if(narrow_range(t,&v,&lo,&hi))fprintf(out,", %lldLL, %lldLL)",lo,hi);}
static bool c_emit_expr(FILE*out,Expr*e,TScope*scope){
    if(!e)return false;
    switch(e->kind){
    case EX_INT:if(e->i==LLONG_MIN)fputs("(-9223372036854775807LL-1LL)",out);else fprintf(out,"%lldLL",e->i);return true;
    case EX_FLOAT:fprintf(out,"%.17g",e->f);return true;
    case EX_STRING:c_string(out,e->s);return true;
    case EX_BOOL:fputs(e->i?"1":"0",out);return true;
    case EX_VAR:{char tb[128];int vix=-1;EnumDecl*ed=enum_of_dotted(e->s,&vix,tb,sizeof(tb));if(ed&&vix>=0){fprintf(out,"(TkEnum_%s){%d, {0}}",ed->name,vix);return true;}fprintf(out,"tk_v_%s",e->s);return true;}
    case EX_STRUCT:{StructDecl*d=find_struct(e->s);if(!d)return false;fprintf(out,"(TkStruct_%s){",e->s);for(size_t i=0;i<d->count;i++){if(i)fputs(", ",out);fprintf(out,".tk_v_%s = ",d->fields[i]);Expr*val=NULL;for(size_t j=0;j<e->argc;j++)if(!strcmp(e->names[j],d->fields[i]))val=e->args[j];if(!val)return false;c_range_open(out,d->types[i]);if(!c_emit_expr(out,val,scope))return false;c_range_close(out,d->types[i]);}fputc('}',out);return true;}
    case EX_FIELD:if(!c_emit_expr(out,e->a,scope))return false;fprintf(out,".tk_v_%s",e->s);return true;
    case EX_ARRAY:fprintf(out,"tk_array_from(%zu",e->argc);for(size_t i=0;i<e->argc;i++){fputs(", ",out);if(!c_emit_expr(out,e->args[i],scope))return false;}fputc(')',out);return true;
    case EX_INDEX:fputs(!strcmp(type_expr(e->a,scope),"str")?"tk_str_get(":"tk_array_get(",out);if(!c_emit_expr(out,e->a,scope))return false;fputs(", ",out);if(!c_emit_expr(out,e->b,scope))return false;fputc(')',out);return true;
    case EX_UNARY:if(!strcmp(e->op,"-")&&strcmp(type_expr(e->a,scope),"float")){fputs("tk_neg_i64(",out);if(!c_emit_expr(out,e->a,scope))return false;fputc(')',out);return true;}fprintf(out,"(%s",!strcmp(e->op,"-")?"-":!strcmp(e->op,"~")?"~":"!");if(!c_emit_expr(out,e->a,scope))return false;fputc(')',out);return true;
    case EX_BINARY:{
        if(!strcmp(type_expr(e->a,scope),"array")||!strcmp(type_expr(e->b,scope),"array")||find_struct(type_expr(e->a,scope))||find_struct(type_expr(e->b,scope))||find_enum(type_expr(e->a,scope))||find_enum(type_expr(e->b,scope)))return false;
        if((e->tok.kind==TK_EQ||e->tok.kind==TK_NE)&&!strcmp(type_expr(e->a,scope),"str")&&!strcmp(type_expr(e->b,scope),"str")){fputs("(",out);if(e->tok.kind==TK_NE)fputc('!',out);fputs("(strcmp(",out);if(!c_emit_expr(out,e->a,scope))return false;fputs(", ",out);if(!c_emit_expr(out,e->b,scope))return false;fputs(") == 0))",out);return true;}
        if(e->tok.kind==TK_PLUS&&!strcmp(type_expr(e->a,scope),"str")&&!strcmp(type_expr(e->b,scope),"str")){fputs("tk_str_concat(",out);if(!c_emit_expr(out,e->a,scope))return false;fputs(", ",out);if(!c_emit_expr(out,e->b,scope))return false;fputc(')',out);return true;}
        if(e->tok.kind==TK_PERCENT&&(!strcmp(type_expr(e->a,scope),"float")||!strcmp(type_expr(e->b,scope),"float")))return false;
        if(e->tok.kind==TK_SLASH){bool fl=!strcmp(type_expr(e->a,scope),"float")||!strcmp(type_expr(e->b,scope),"float");fprintf(out,fl?"tk_div_f64(":"tk_div_i64(");if(!c_emit_expr(out,e->a,scope))return false;fputs(", ",out);if(!c_emit_expr(out,e->b,scope))return false;fputc(')',out);return true;}
        if((e->tok.kind==TK_PLUS||e->tok.kind==TK_MINUS||e->tok.kind==TK_STAR)&&strcmp(type_expr(e->a,scope),"float")&&strcmp(type_expr(e->b,scope),"float")){fputs(e->tok.kind==TK_PLUS?"tk_add_i64(":e->tok.kind==TK_MINUS?"tk_sub_i64(":"tk_mul_i64(",out);if(!c_emit_expr(out,e->a,scope))return false;fputs(", ",out);if(!c_emit_expr(out,e->b,scope))return false;fputc(')',out);return true;}if(e->tok.kind==TK_PERCENT){fputs("tk_mod_i64(",out);if(!c_emit_expr(out,e->a,scope))return false;fputs(", ",out);if(!c_emit_expr(out,e->b,scope))return false;fputc(')',out);return true;}
        if(e->tok.kind==TK_SHL||e->tok.kind==TK_SHR){fputs(e->tok.kind==TK_SHL?"tk_shl_i64(":"tk_shr_i64(",out);if(!c_emit_expr(out,e->a,scope))return false;fputs(", ",out);if(!c_emit_expr(out,e->b,scope))return false;fputc(')',out);return true;}
        const char*op=NULL;switch(e->tok.kind){case TK_PLUS:op="+";break;case TK_MINUS:op="-";break;case TK_STAR:op="*";break;case TK_SLASH:op="/";break;case TK_PERCENT:op="%";break;case TK_EQ:op="==";break;case TK_NE:op="!=";break;case TK_LT:op="<";break;case TK_LE:op="<=";break;case TK_GT:op=">";break;case TK_GE:op=">=";break;case TK_AND:op="&&";break;case TK_OR:op="||";break;case TK_BIT_AND:op="&";break;case TK_BIT_OR:op="|";break;case TK_BIT_XOR:op="^";break;case TK_SHL:op="<<";break;case TK_SHR:op=">>";break;default:return false;}
        fputc('(',out);if(!c_emit_expr(out,e->a,scope))return false;fprintf(out," %s ",op);if(!c_emit_expr(out,e->b,scope))return false;fputc(')',out);return true;
    }
    case EX_CALL:{
        char tb[128];int vix=-1;EnumDecl*ed=enum_of_dotted(e->s,&vix,tb,sizeof(tb));
        if(ed&&vix>=0){
            const char*pt=canon_type(ed->payloads[vix]);
            const char*member=!strcmp(pt,"float")?"f":!strcmp(pt,"str")?"s":"i";
            if(strcmp(pt,"int")&&strcmp(pt,"float")&&strcmp(pt,"str")&&strcmp(pt,"bool"))return false;
            fprintf(out,"(TkEnum_%s){%d, {.%s = ",ed->name,vix,member);
            if(e->argc!=1)return false;
            c_range_open(out,ed->payloads[vix]);if(!c_emit_expr(out,e->args[0],scope))return false;c_range_close(out,ed->payloads[vix]);
            fputs("}}",out);return true;
        }
        if(!strcmp(e->s,"out")||!strcmp(e->s,"print"))return false;
        if(!strcmp(e->s,"len")){if(e->argc!=1)return false;if(!strcmp(type_expr(e->args[0],scope),"str")){fputs("((long long)strlen(",out);if(!c_emit_expr(out,e->args[0],scope))return false;fputs("))",out);return true;}fputs("((long long)(",out);if(!c_emit_expr(out,e->args[0],scope))return false;fputs(").len)",out);return true;}
        if(!strncmp(e->s,"str.",4)){
            const char*fn=!strcmp(e->s,"str.slice")?"tk_str_slice":!strcmp(e->s,"str.contains")?"tk_str_contains":!strcmp(e->s,"str.starts")?"tk_str_starts":!strcmp(e->s,"str.ends")?"tk_str_ends":"tk_str_find";
            fprintf(out,"%s(",fn);for(size_t i=0;i<e->argc;i++){if(i)fputs(", ",out);if(!c_emit_expr(out,e->args[i],scope))return false;}fputc(')',out);return true;
        }
        if(!strncmp(e->s,"net.",4)){fputs(!strcmp(e->s,"net.read")?"\"\"":"(-1LL)",out);return true;}if(!strcmp(e->s,"fs.read")){if(e->argc!=1)return false;fputs("tk_fs_read(",out);if(!c_emit_expr(out,e->args[0],scope))return false;fputc(')',out);return true;}
        if(!strcmp(e->s,"fs.make_executable")){fputs("1",out);return true;}if(!strcmp(e->s,"fs.write")){if(e->argc!=2)return false;fputs("tk_fs_write(",out);if(!c_emit_expr(out,e->args[0],scope))return false;fputs(", ",out);if(!c_emit_expr(out,e->args[1],scope))return false;fputc(')',out);return true;}
        if(!strcmp(e->s,"fs.exists")){if(e->argc!=1)return false;fputs("tk_fs_exists(",out);if(!c_emit_expr(out,e->args[0],scope))return false;fputc(')',out);return true;}
        if(!strcmp(e->s,"fs.write_bytes")){if(e->argc!=2)return false;fputs("tk_fs_write_bytes(",out);if(!c_emit_expr(out,e->args[0],scope))return false;fputs(", ",out);if(!c_emit_expr(out,e->args[1],scope))return false;fputc(')',out);return true;}
        if(!strcmp(e->s,"fs.read_bytes")){if(e->argc!=1)return false;fputs("tk_fs_read_bytes(",out);if(!c_emit_expr(out,e->args[0],scope))return false;fputc(')',out);return true;}
        if(!strcmp(e->s,"env")){if(e->argc!=1)return false;fputs("tk_env(",out);if(!c_emit_expr(out,e->args[0],scope))return false;fputc(')',out);return true;}if(!strcmp(e->s,"arena_reset")){fputs("1LL",out);return true;}if(!strcmp(e->s,"sys_host")){fputs("(\n#ifdef _WIN32\n1LL\n#elif defined(__APPLE__)\n2LL\n#else\n0LL\n#endif\n)",out);return true;}if(!strcmp(e->s,"exec_from")){fputs("127LL",out);return true;}if(!strcmp(e->s,"sys_run")){fputs("127LL",out);return true;}if(!strcmp(e->s,"input")){fputs("tk_input()",out);return true;}if(!strcmp(e->s,"argc")){fputs("tk_argc_value",out);return true;}if(!strcmp(e->s,"argv")){if(e->argc!=1)return false;fputs("tk_argv_at(",out);if(!c_emit_expr(out,e->args[0],scope))return false;fputc(')',out);return true;}if(!strcmp(e->s,"push")){if(e->argc!=2)return false;fputs("tk_array_push(",out);if(!c_emit_expr(out,e->args[0],scope))return false;fputs(", ",out);if(!c_emit_expr(out,e->args[1],scope))return false;fputc(')',out);return true;}
        fprintf(out,"tk_fn_%s(",e->s);for(size_t i=0;i<e->argc;i++){if(i)fputs(", ",out);if(!c_emit_expr(out,e->args[i],scope))return false;}fputc(')',out);return true;
    }
    }
    return false;
}
static bool c_emit_stmt(FILE*out,Stmt*s,TScope*scope,int depth){
    if(!s)return true;
    switch(s->kind){
    case ST_BLOCK:{TScope child={0};child.parent=scope;fputs("{\n",out);for(size_t i=0;i<s->count;i++)if(!c_emit_stmt(out,s->items[i],&child,depth+1))return false;for(int i=0;i<depth;i++)fputs("  ",out);fputs("}\n",out);return true;}
    case ST_VAR:{const char*t= s->type?canon_type(s->type):type_expr(s->expr,scope);const char*ct=c_type(t);if(!ct||!strcmp(ct,"void"))return false;for(int i=0;i<depth;i++)fputs("  ",out);if(!s->mut&&strncmp(ct,"const ",6)!=0)fputs("const ",out);fprintf(out,"%s tk_v_%s = ",ct,s->name);c_range_open(out,s->type);if(!c_emit_expr(out,s->expr,scope))return false;c_range_close(out,s->type);fputs(";\n",out);type_add(scope,s->name,s->type?s->type:t,s->mut);return true;}
    case ST_ASSIGN:{TBind*b=type_find(scope,s->name);const char*vt=b?b->type:NULL;for(int i=0;i<depth;i++)fputs("  ",out);fprintf(out,"tk_v_%s = ",s->name);c_range_open(out,vt);if(!c_emit_expr(out,s->expr,scope))return false;c_range_close(out,vt);fputs(";\n",out);return true;}
    case ST_FIELD_ASSIGN:{TBind*b=type_find(scope,s->name);StructDecl*d=b?find_struct(canon_type(b->type)):NULL;int fi=d?struct_field_index(d,s->type):-1;const char*ft=fi>=0?d->types[fi]:NULL;for(int i=0;i<depth;i++)fputs("  ",out);fprintf(out,"tk_v_%s.tk_v_%s = ",s->name,s->type);c_range_open(out,ft);if(!c_emit_expr(out,s->expr,scope))return false;c_range_close(out,ft);fputs(";\n",out);return true;}
    case ST_MATCH:{
        const char*m=type_expr(s->condition,scope);EnumDecl*d=find_enum(m);if(!d)return false;
        for(int i=0;i<depth;i++)fputs("  ",out);
        fprintf(out,"{ TkEnum_%s tk_match_%u_%u = ",d->name,s->tok.line,s->tok.col);
        if(!c_emit_expr(out,s->condition,scope))return false;
        fputs("; ",out);
        bool first=true;
        for(size_t i=0;i<s->count;i++){
            Stmt*arm=s->items[i];
            if(!first)fputs("else ",out);
            first=false;
            if(strcmp(arm->name,"_")){
                int ix=enum_variant_index(d,arm->name);if(ix<0)return false;
                fprintf(out,"if (tk_match_%u_%u.tag == %d) ",s->tok.line,s->tok.col,ix);
            }
            TScope child={0};child.parent=scope;
            if(arm->type){
                int ix=enum_variant_index(d,arm->name);
                const char*pt=canon_type(d->payloads[ix]);
                const char*ct=c_type(pt);if(!ct)return false;
                const char*member=!strcmp(pt,"float")?"f":!strcmp(pt,"str")?"s":"i";
                fprintf(out,"{ const %s tk_v_%s = tk_match_%u_%u.payload.%s; ",ct,arm->type,s->tok.line,s->tok.col,member);
                type_add(&child,arm->type,pt,false);
                if(!c_emit_stmt(out,arm->then_branch,&child,depth))return false;
                fputs("} ",out);
            }else{
                if(!c_emit_stmt(out,arm->then_branch,&child,depth))return false;
            }
        }
        bool wild=false;for(size_t i=0;i<s->count;i++)if(!strcmp(s->items[i]->name,"_"))wild=true;
        if(!wild)fputs("else { fputs(\"Tk runtime error: match is not exhaustive\\n\", stderr); exit(1); } ",out);
        fputs("}\n",out);return true;
    }
    case ST_INDEX_FIELD_ASSIGN:fprintf(stderr,"TK-C001: generated C does not support struct-element field assignment yet\n");return false;
    case ST_INDEX_ASSIGN:for(int i=0;i<depth;i++)fputs("  ",out);if(s->type)fprintf(out,"tk_array_set(&tk_v_%s.tk_v_%s, ",s->name,s->type);else fprintf(out,"tk_array_set(&tk_v_%s, ",s->name);if(!c_emit_expr(out,s->condition,scope))return false;fputs(", ",out);if(!c_emit_expr(out,s->expr,scope))return false;fputs(");\n",out);return true;
    case ST_EXPR:{Expr*e=s->expr;if(e&&e->kind==EX_CALL&&(!strcmp(e->s,"out")||!strcmp(e->s,"print"))){for(size_t i=0;i<e->argc;i++){if(i){for(int j=0;j<depth;j++)fputs("  ",out);fputs("printf(\" \");\n",out);}const char*t=type_expr(e->args[i],scope);for(int j=0;j<depth;j++)fputs("  ",out);if(find_struct(t)||find_enum(t)){fprintf(out,"tk_print_%s_%s(",find_struct(t)?"struct":"enum",t);if(!c_emit_expr(out,e->args[i],scope))return false;fputs(");\n",out);continue;}if(!strcmp(t,"array")){fputs("tk_array_print(",out);if(!c_emit_expr(out,e->args[i],scope))return false;fputs(");\n",out);continue;}if(!strcmp(t,"float"))fputs("printf(\"%.15g\", (double)(",out);else if(!strcmp(t,"str"))fputs("printf(\"%s\", (const char*)(",out);else if(!strcmp(t,"bool"))fputs("printf(\"%s\", (",out);else fputs("printf(\"%lld\", (long long)(",out);if(!c_emit_expr(out,e->args[i],scope))return false;if(!strcmp(t,"bool"))fputs(") ? \"true\" : \"false\");\n",out);else fputs("));\n",out);}for(int j=0;j<depth;j++)fputs("  ",out);fputs("putchar('\\n');\n",out);return true;}for(int i=0;i<depth;i++)fputs("  ",out);fputs("(void)(",out);if(!c_emit_expr(out,e,scope))return false;fputs(");\n",out);return true;}
    case ST_IF:for(int i=0;i<depth;i++)fputs("  ",out);fputs("if (",out);if(!c_emit_expr(out,s->condition,scope))return false;fputs(") ",out);if(!c_emit_stmt(out,s->then_branch,scope,depth))return false;if(s->else_branch){for(int i=0;i<depth;i++)fputs("  ",out);fputs("else ",out);if(!c_emit_stmt(out,s->else_branch,scope,depth))return false;}return true;
    case ST_WHILE:for(int i=0;i<depth;i++)fputs("  ",out);fputs("while (",out);if(!c_emit_expr(out,s->condition,scope))return false;fputs(") ",out);if(!c_emit_stmt(out,s->then_branch,scope,depth))return false;return true;
    case ST_FOR:{
        for(int i=0;i<depth;i++)fputs("  ",out);
        if(s->type&&!strcmp(s->type,"array")){
            fprintf(out,"{ TkArray tk_for_arr_%u_%u = ",s->tok.line,s->tok.col);
            if(!c_emit_expr(out,s->condition,scope))return false;
            fprintf(out,"; for (size_t tk_for_idx_%u_%u = 0; tk_for_idx_%u_%u < tk_for_arr_%u_%u.len; tk_for_idx_%u_%u++) { const long long tk_v_%s = tk_for_arr_%u_%u.items[tk_for_idx_%u_%u]; ",
                s->tok.line,s->tok.col,s->tok.line,s->tok.col,s->tok.line,s->tok.col,s->tok.line,s->tok.col,s->name,s->tok.line,s->tok.col,s->tok.line,s->tok.col);
            TScope child={0};child.parent=scope;type_add(&child,s->name,"int",false);
            if(!c_emit_stmt(out,s->then_branch,&child,depth))return false;
            fputs(" } }\n",out);return true;
        }
        fprintf(out,"{ long long tk_for_end_%u_%u = ",s->tok.line,s->tok.col);
        if(!c_emit_expr(out,s->expr,scope))return false;
        fprintf(out,"; long long tk_for_step_%u_%u = ",s->tok.line,s->tok.col);
        if(s->step){if(!c_emit_expr(out,s->step,scope))return false;}else fputc('1',out);
        fprintf(out,"; if (tk_for_step_%u_%u == 0) { fputs(\"Tk runtime error: for loop step cannot be zero\\n\", stderr); exit(1); } ",
            s->tok.line,s->tok.col);
        fprintf(out,"int tk_for_done_%u_%u = 0; for (long long tk_v_%s = ",s->tok.line,s->tok.col,s->name);
        if(!c_emit_expr(out,s->condition,scope))return false;
        fprintf(out,"; !tk_for_done_%u_%u && (tk_for_step_%u_%u > 0 ? (tk_v_%s %s tk_for_end_%u_%u) : (tk_v_%s %s tk_for_end_%u_%u)); ",
            s->tok.line,s->tok.col,s->tok.line,s->tok.col,s->name,s->inclusive?"<=":"<",s->tok.line,s->tok.col,
            s->name,s->inclusive?">=":">",s->tok.line,s->tok.col);
        if(s->inclusive)
            fprintf(out,"tk_for_done_%u_%u = (tk_v_%s == tk_for_end_%u_%u), tk_v_%s = tk_for_done_%u_%u ? tk_v_%s : tk_add_i64(tk_v_%s, tk_for_step_%u_%u)) ",
                s->tok.line,s->tok.col,s->name,s->tok.line,s->tok.col,s->name,s->tok.line,s->tok.col,s->name,s->name,s->tok.line,s->tok.col);
        else
            fprintf(out,"tk_v_%s = tk_add_i64(tk_v_%s, tk_for_step_%u_%u)) ",
                s->name,s->name,s->tok.line,s->tok.col);
        TScope child={0};child.parent=scope;type_add(&child,s->name,"int",false);
        if(!c_emit_stmt(out,s->then_branch,&child,depth))return false;
        fputs(" }\n",out);return true;
    }
    case ST_BREAK:for(int i=0;i<depth;i++)fputs("  ",out);fputs("break;\n",out);return true;
    case ST_CONTINUE:for(int i=0;i<depth;i++)fputs("  ",out);fputs("continue;\n",out);return true;
    case ST_RETURN:for(int i=0;i<depth;i++)fputs("  ",out);fputs("return",out);if(s->expr){fputc(' ',out);if(!c_emit_expr(out,s->expr,scope))return false;}fputs(";\n",out);return true;
    }
    return false;
}
static bool c_emit_program(FILE*out){
    fputs("#include <stdio.h>\n#include <stdint.h>\n#include <stdbool.h>\n#include <string.h>\n#include <stdlib.h>\n#include <limits.h>\n#include <stdarg.h>\ntypedef struct{long long*items;size_t len;size_t cap;}TkArray;\nstatic inline TkArray tk_array_from(size_t n,...){TkArray a;a.len=n;a.cap=n?n:1;a.items=malloc(a.cap*sizeof(long long));if(!a.items){fputs(\"Tk runtime error: out of memory\\n\",stderr);exit(1);}va_list ap;va_start(ap,n);for(size_t i=0;i<n;i++)a.items[i]=va_arg(ap,long long);va_end(ap);return a;}\nstatic inline long long tk_array_get(TkArray a,long long i){if(i<0||(size_t)i>=a.len){fputs(\"Tk runtime error: array index out of bounds\\n\",stderr);exit(1);}return a.items[i];}\nstatic inline void tk_array_set(TkArray*a,long long i,long long v){if(i<0||(size_t)i>=a->len){fputs(\"Tk runtime error: array index out of bounds\\n\",stderr);exit(1);}a->items[i]=v;}\nstatic inline TkArray tk_array_push(TkArray a,long long v){if(a.len>=a.cap){a.cap=a.cap?a.cap*2:8;a.items=realloc(a.items,a.cap*sizeof(long long));if(!a.items){fputs(\"Tk runtime error: out of memory\\n\",stderr);exit(1);}}a.items[a.len++]=v;return a;}\nstatic inline void tk_array_print(TkArray a){putchar('[');for(size_t i=0;i<a.len;i++){if(i)printf(\", \");printf(\"%lld\",a.items[i]);}putchar(']');}\n",out);
    fputs("static inline long long tk_str_get(const char*s,long long i){size_t n=strlen(s);if(i<0||(size_t)i>=n){fputs(\"Tk runtime error: string index out of bounds\\n\",stderr);exit(1);}return (unsigned char)s[i];}\nstatic inline int tk_valid_utf8(const unsigned char*s,size_t n){size_t i=0;while(i<n){unsigned char c=s[i];if(c==0)return 0;if(c<0x80){i++;continue;}size_t extra;unsigned long cp;if((c&0xE0)==0xC0){extra=1;cp=c&0x1F;if(cp<2)return 0;}else if((c&0xF0)==0xE0){extra=2;cp=c&0x0F;}else if((c&0xF8)==0xF0){extra=3;cp=c&0x07;if(cp>4)return 0;}else return 0;if(i+extra>=n)return 0;for(size_t j=1;j<=extra;j++){unsigned char q=s[i+j];if((q&0xC0)!=0x80)return 0;cp=(cp<<6)|(q&0x3F);}if(extra==2&&(cp<0x800||(cp>=0xD800&&cp<=0xDFFF)))return 0;if(extra==3&&(cp<0x10000||cp>0x10FFFF))return 0;i+=extra+1;}return 1;}\nstatic inline const char*tk_fs_read(const char*path){FILE*f=fopen(path,\"rb\");if(!f){fputs(\"Tk runtime error: cannot read file\\n\",stderr);exit(1);}size_t cap=4096,len=0;char*b=malloc(cap);if(!b){fclose(f);fputs(\"Tk runtime error: out of memory\\n\",stderr);exit(1);}for(;;){if(len+2048+1>cap){cap*=2;char*nb=realloc(b,cap);if(!nb){free(b);fclose(f);fputs(\"Tk runtime error: out of memory\\n\",stderr);exit(1);}b=nb;}size_t got=fread(b+len,1,2048,f);len+=got;if(got<2048){if(ferror(f)){free(b);fclose(f);fputs(\"Tk runtime error: cannot read file\\n\",stderr);exit(1);}break;}}fclose(f);b[len]=0;if(!tk_valid_utf8((const unsigned char*)b,len)){free(b);fputs(\"Tk runtime error: file is not valid UTF-8 text\\n\",stderr);exit(1);}return b;}\nstatic inline int tk_fs_write(const char*path,const char*text){FILE*f=fopen(path,\"wb\");if(!f){fputs(\"Tk runtime error: cannot write file\\n\",stderr);exit(1);}size_t n=strlen(text);int ok=fwrite(text,1,n,f)==n;if(fclose(f)!=0)ok=0;if(!ok){fputs(\"Tk runtime error: cannot write file\\n\",stderr);exit(1);}return 1;}\nstatic inline int tk_fs_exists(const char*path){FILE*f=fopen(path,\"rb\");if(!f)return 0;fclose(f);return 1;}\nstatic inline int tk_fs_write_bytes(const char*path,TkArray bytes){FILE*f=fopen(path,\"wb\");if(!f){fputs(\"Tk runtime error: cannot write file\\n\",stderr);exit(1);}for(size_t i=0;i<bytes.len;i++){unsigned char c=(unsigned char)(bytes.items[i]&255);if(fwrite(&c,1,1,f)!=1){fclose(f);fputs(\"Tk runtime error: cannot write file\\n\",stderr);exit(1);}}if(fclose(f)!=0){fputs(\"Tk runtime error: cannot write file\\n\",stderr);exit(1);}return 1;}\nstatic inline TkArray tk_fs_read_bytes(const char*path){FILE*f=fopen(path,\"rb\");if(!f){fputs(\"Tk runtime error: cannot read file\\n\",stderr);exit(1);}TkArray a;a.len=0;a.cap=4096;a.items=malloc(a.cap*sizeof(long long));int c;while((c=fgetc(f))!=EOF){if(a.len>=a.cap){a.cap*=2;a.items=realloc(a.items,a.cap*sizeof(long long));}a.items[a.len++]=c;}fclose(f);return a;}\nstatic inline long long tk_div_i64(long long a,long long b){if(!b){fputs(\"Tk runtime error: division by zero\\n\",stderr);exit(1);}if(a==LLONG_MIN&&b==-1){fputs(\"Tk runtime error: integer overflow\\n\",stderr);exit(1);}return a/b;}\nstatic inline long long tk_mod_i64(long long a,long long b){if(!b){fputs(\"Tk runtime error: remainder by zero\\n\",stderr);exit(1);}if(a==LLONG_MIN&&b==-1){fputs(\"Tk runtime error: integer overflow\\n\",stderr);exit(1);}return a%b;}\nstatic inline double tk_div_f64(double a,double b){if(b==0.0){fputs(\"Tk runtime error: division by zero\\n\",stderr);exit(1);}return a/b;}\nstatic inline long long tk_add_i64(long long a,long long b){long long r;if(__builtin_add_overflow(a,b,&r)){fputs(\"Tk runtime error: integer overflow\\n\",stderr);exit(1);}return r;}\nstatic inline long long tk_sub_i64(long long a,long long b){long long r;if(__builtin_sub_overflow(a,b,&r)){fputs(\"Tk runtime error: integer overflow\\n\",stderr);exit(1);}return r;}\nstatic inline long long tk_mul_i64(long long a,long long b){long long r;if(__builtin_mul_overflow(a,b,&r)){fputs(\"Tk runtime error: integer overflow\\n\",stderr);exit(1);}return r;}\nstatic inline long long tk_neg_i64(long long a){if(a==LLONG_MIN){fputs(\"Tk runtime error: integer overflow\\n\",stderr);exit(1);}return -a;}\nstatic inline long long tk_shl_i64(long long a,long long b){if(b<0||b>63){fputs(\"Tk runtime error: shift count out of range\\n\",stderr);exit(1);}return (long long)((unsigned long long)a<<b);}\nstatic inline long long tk_shr_i64(long long a,long long b){if(b<0||b>63){fputs(\"Tk runtime error: shift count out of range\\n\",stderr);exit(1);}return a>>b;}\n",out);
    fputs("static inline long long tk_range_i64(long long v,long long lo,long long hi){if(v<lo||v>hi){fputs(\"Tk runtime error: integer overflow\\n\",stderr);exit(1);}return v;}\nstatic inline const char*tk_str_concat(const char*a,const char*b){size_t na=strlen(a),nb=strlen(b);char*r=malloc(na+nb+1);if(!r){fputs(\"Tk runtime error: out of memory\\n\",stderr);exit(1);}memcpy(r,a,na);memcpy(r+na,b,nb+1);return r;}\nstatic inline const char*tk_str_slice(const char*s,long long a,long long b){long long n=(long long)strlen(s);if(a<0||b<a||b>n){fputs(\"Tk runtime error: str.slice out of bounds\\n\",stderr);exit(1);}char*r=malloc((size_t)(b-a)+1);if(!r){fputs(\"Tk runtime error: out of memory\\n\",stderr);exit(1);}memcpy(r,s+a,(size_t)(b-a));r[b-a]=0;return r;}\nstatic inline int tk_str_contains(const char*h,const char*n){return n[0]==0||strstr(h,n)!=NULL;}\nstatic inline int tk_str_starts(const char*h,const char*n){size_t nn=strlen(n);return nn<=strlen(h)&&!memcmp(h,n,nn);}\nstatic inline int tk_str_ends(const char*h,const char*n){size_t hn=strlen(h),nn=strlen(n);return nn<=hn&&!memcmp(h+hn-nn,n,nn);}\nstatic inline long long tk_str_find(const char*h,const char*n){const char*f=n[0]?strstr(h,n):h;return f?(long long)(f-h):-1;}\nstatic long long tk_call_depth=0;\nstatic long long tk_argc_value=0;static char**tk_argv_value=NULL;\nstatic inline const char*tk_env(const char*n){const char*v=getenv(n);return v?v:\"\";}\nstatic inline const char*tk_input(void){static char buf[65536];if(!fgets(buf,sizeof(buf),stdin))return \"\";size_t n=strlen(buf);while(n&&(buf[n-1]=='\\n'||buf[n-1]=='\\r'))buf[--n]=0;return buf;}\nstatic inline const char*tk_argv_at(long long i){if(i<0||i>=tk_argc_value){fputs(\"Tk runtime error: argv index out of bounds\\n\",stderr);exit(1);}return tk_argv_value[i];}\n\n",out);
    for(ConstDecl*d=const_decls;d;d=d->next){
        const char*ct=c_type(d->type?d->type:"int");if(!ct||!strcmp(ct,"void"))return false;
        if(strncmp(ct,"const ",6))fprintf(out,"static const %s tk_v_%s = ",ct,d->name);
        else fprintf(out,"static %s tk_v_%s = ",ct,d->name);
        TScope cs={0};if(!c_emit_expr(out,d->expr,&cs))return false;fputs(";\n",out);
    }
    for(StructDecl*d=struct_decls;d;d=d->next){
        fprintf(out,"typedef struct { ");
        for(size_t i=0;i<d->count;i++){const char*ct=c_type(d->types[i]);if(!ct||!strcmp(ct,"void"))return false;fprintf(out,"%s tk_v_%s; ",ct,d->fields[i]);}
        fprintf(out,"} TkStruct_%s;\n",d->name);
    }
    for(EnumDecl*d=enum_decls;d;d=d->next)
        fprintf(out,"typedef struct { long long tag; union { long long i; double f; const char*s; } payload; } TkEnum_%s;\n",d->name);
    for(StructDecl*d=struct_decls;d;d=d->next)
        fprintf(out,"static inline void tk_print_struct_%s(TkStruct_%s v);\n",d->name,d->name);
    for(EnumDecl*d=enum_decls;d;d=d->next)
        fprintf(out,"static inline void tk_print_enum_%s(TkEnum_%s v);\n",d->name,d->name);
    for(StructDecl*d=struct_decls;d;d=d->next){
        fprintf(out,"static inline void tk_print_struct_%s(TkStruct_%s v){ printf(\"%s{\"); ",d->name,d->name,d->name);
        for(size_t i=0;i<d->count;i++){
            const char*t=canon_type(d->types[i]);
            if(i)fputs("printf(\", \"); ",out);
            fprintf(out,"printf(\"%s: \"); ",d->fields[i]);
            if(find_struct(t))fprintf(out,"tk_print_struct_%s(v.tk_v_%s); ",t,d->fields[i]);
            else if(find_enum(t))fprintf(out,"tk_print_enum_%s(v.tk_v_%s); ",t,d->fields[i]);
            else if(!strcmp(t,"array"))fprintf(out,"tk_array_print(v.tk_v_%s); ",d->fields[i]);
            else if(!strcmp(t,"float"))fprintf(out,"printf(\"%%.15g\", v.tk_v_%s); ",d->fields[i]);
            else if(!strcmp(t,"str"))fprintf(out,"printf(\"%%s\", v.tk_v_%s); ",d->fields[i]);
            else if(!strcmp(t,"bool"))fprintf(out,"printf(\"%%s\", v.tk_v_%s ? \"true\" : \"false\"); ",d->fields[i]);
            else fprintf(out,"printf(\"%%lld\", v.tk_v_%s); ",d->fields[i]);
        }
        fputs("putchar('}'); }\n",out);
    }
    for(EnumDecl*d=enum_decls;d;d=d->next){
        fprintf(out,"static inline void tk_print_enum_%s(TkEnum_%s v){ switch(v.tag){ ",d->name,d->name);
        for(size_t i=0;i<d->count;i++){
            fprintf(out,"case %zu: printf(\"%s.%s\"); ",i,d->name,d->variants[i]);
            if(d->payloads[i]){
                const char*t=canon_type(d->payloads[i]);
                if(!strcmp(t,"float"))fputs("printf(\"(% .15g)\", v.payload.f); ",out);
                else if(!strcmp(t,"str"))fputs("printf(\"(%s)\", v.payload.s); ",out);
                else if(!strcmp(t,"bool"))fputs("printf(\"(%s)\", v.payload.i ? \"true\" : \"false\"); ",out);
                else fputs("printf(\"(%lld)\", v.payload.i); ",out);
            }
            fputs("break; ",out);
        }
        fputs("default: printf(\"?\"); break; } }\n",out);
    }
    for(Function*f=functions;f;f=f->next){
        if(!f->body)continue;
        const char*rt=c_type(f->return_type?f->return_type:"void");if(!rt)return false;
        for(int pass=0;pass<2;pass++){
            fprintf(out,"%s %s_%s(",rt,pass?"tk_impl":"tk_fn",f->name);
            if(!f->param_count)fputs("void",out);
            for(size_t i=0;i<f->param_count;i++){
                const char*pt=c_type(f->types[i]?f->types[i]:"i32");
                if(!pt||!strcmp(pt,"void"))return false;
                if(i)fputs(", ",out);
                fprintf(out,"%s tk_v_%s",pt,f->params[i]);
            }
            fputs(");\n",out);
        }
    }
    fputc('\n',out);
    for(Function*f=functions;f;f=f->next){
        if(!f->body)continue;
        const char*rt=c_type(f->return_type?f->return_type:"void");
        fprintf(out,"%s tk_impl_%s(",rt,f->name);
        if(!f->param_count)fputs("void",out);
        for(size_t i=0;i<f->param_count;i++){
            const char*pt=c_type(f->types[i]?f->types[i]:"i32");
            if(i)fputs(", ",out);
            fprintf(out,"%s tk_v_%s",pt,f->params[i]);
        }
        fputs(") ",out);
        TScope scope={0};
        for(size_t i=0;i<f->param_count;i++)type_add(&scope,f->params[i],f->types[i]?f->types[i]:"i32",f->muts&&f->muts[i]);
        if(!c_emit_stmt(out,f->body,&scope,0))return false;
        fprintf(out,"\n%s tk_fn_%s(",rt,f->name);
        if(!f->param_count)fputs("void",out);
        for(size_t i=0;i<f->param_count;i++){
            const char*pt=c_type(f->types[i]?f->types[i]:"i32");
            if(i)fputs(", ",out);
            fprintf(out,"%s tk_v_%s",pt,f->params[i]);
        }
        fputs(") {\n  if (++tk_call_depth > 512) { fputs(\"Tk runtime error: maximum call depth exceeded\\n\", stderr); exit(1); }\n",out);
        for(size_t i=0;i<f->param_count;i++){long long lo,hi,v=0;if(narrow_range(f->types?f->types[i]:NULL,&v,&lo,&hi))fprintf(out,"  tk_v_%s = tk_range_i64(tk_v_%s, %lldLL, %lldLL);\n",f->params[i],f->params[i],lo,hi);}
        if(strcmp(rt,"void"))fprintf(out,"  %s tk_result = tk_impl_%s(",rt,f->name);
        else fprintf(out,"  tk_impl_%s(",f->name);
        for(size_t i=0;i<f->param_count;i++){if(i)fputs(", ",out);fprintf(out,"tk_v_%s",f->params[i]);}
        fputs(");\n  tk_call_depth--;\n",out);
        if(strcmp(rt,"void")){long long lo,hi,v=0;if(narrow_range(f->return_type,&v,&lo,&hi))fprintf(out,"  return tk_range_i64(tk_result, %lldLL, %lldLL);\n",lo,hi);else fputs("  return tk_result;\n",out);}
        fputs("}\n",out);
    }
    {Function*mf=find_function("main");if(mf&&!strcmp(canon_type(mf->return_type?mf->return_type:"void"),"void"))fputs("int main(int argc,char**argv) { tk_argc_value=argc; tk_argv_value=argv; tk_fn_main(); return 0; }\n",out);else fputs("int main(int argc,char**argv) { tk_argc_value=argc; tk_argv_value=argv; return (int)tk_fn_main(); }\n",out);}return !ferror(out);
}

/* Module loading: use "relative/path.tk" imports functions from another
 * Tk file, resolved relative to the importing file. Imported main() is
 * skipped so self-test files can be reused as modules. Cycles are errors;
 * each file is loaded once. */
typedef struct PathNode{char*path;struct PathNode*next;}PathNode;
static PathNode*loaded_paths=NULL;
static PathNode*loading_paths=NULL;
static bool path_list_has(PathNode*n,const char*path){for(;n;n=n->next)if(!strcmp(n->path,path))return true;return false;}
static void path_list_add(PathNode**n,const char*path){PathNode*x=calloc(1,sizeof(*x));x->path=malloc(strlen(path)+1);strcpy(x->path,path);x->next=*n;*n=x;}
static void path_list_remove(PathNode**n,const char*path){while(*n){if(!strcmp((*n)->path,path)){*n=(*n)->next;return;}n=&(*n)->next;}}
static char*normalize_path(const char*path){
    char*copy=malloc(strlen(path)+1);strcpy(copy,path);
    for(char*q=copy;*q;q++)if(*q=='\\')*q='/';
    char**parts=NULL;size_t count=0;bool absolute=copy[0]=='/';
    for(char*part=copy;;){
        while(*part=='/')part++;
        if(!*part)break;
        char*slash=strchr(part,'/');
        if(slash)*slash=0;
        if(!strcmp(part,".")){if(!slash)break;
            part=slash+1;continue;}
        if(!strcmp(part,"..")){
            if(count&&strcmp(parts[count-1],".."))count--;
            else if(!absolute){parts=realloc(parts,(count+1)*sizeof(char*));parts[count++]=part;}
            if(!slash)break;
            part=slash+1;continue;
        }
        parts=realloc(parts,(count+1)*sizeof(char*));parts[count++]=part;
        if(!slash)break;
        part=slash+1;
    }
    size_t total=2;for(size_t i=0;i<count;i++)total+=strlen(parts[i])+1;
    char*out=malloc(total);out[0]=0;if(absolute)strcat(out,"/");
    for(size_t i=0;i<count;i++){if(i)strcat(out,"/");strcat(out,parts[i]);}
    if(!count&&!absolute)strcpy(out,".");
    return out;
}
static char*join_module_path(const char*importer,const char*module){
    if(module[0]=='/'||(module[0]&&module[1]==':'))return normalize_path(module);
    const char*slash=strrchr(importer,'/');
    const char*bslash=strrchr(importer,'\\');
    if(bslash&&(!slash||bslash>slash))slash=bslash;
    if(!slash)return normalize_path(module);
    size_t dir=(size_t)(slash-importer);
    char*joined=malloc(dir+strlen(module)+2);
    memcpy(joined,importer,dir);joined[dir]='/';strcpy(joined+dir+1,module);
    char*norm=normalize_path(joined);free(joined);return norm;
}
static Function*append_functions(Function*head,Function*more){
    if(!head)return more;
    Function*tail=head;while(tail->next)tail=tail->next;tail->next=more;return head;
}
static bool load_file(const char*path,bool is_root,Function**out){
    char*norm=normalize_path(path);
    if(path_list_has(loaded_paths,norm)){*out=NULL;return true;}
    if(path_list_has(loading_paths,norm)){
        fprintf(stderr,"TK-M001: module cycle detected at %s\n",norm);return false;
    }
    size_t len=0;char*text=read_file(norm,&len);
    if(!text){fprintf(stderr,"TK-M001: cannot load module: %s\n",norm);return false;}
    Tokens ts={0};
    if(!lex_all(text,len,&ts)){fprintf(stderr,"TK-M001: module failed to lex: %s\n",norm);return false;}
    Parser parser={text,&ts,0,false,false};
    Function*own=parse_program(&parser);
    Import*imports=current_imports;
    if(parser.failed){fprintf(stderr,"TK-M001: module failed to parse: %s\n",norm);return false;}
    path_list_add(&loading_paths,norm);
    Function*merged=NULL;
    for(Import*im=imports;im;im=im->next){
        char*child=join_module_path(norm,im->path);
        Function*child_fns=NULL;
        if(!load_file(child,false,&child_fns)){
            fprintf(stderr,"TK-M001: %u:%u: imported from %s\n",im->tok.line,im->tok.col,norm);
            return false;
        }
        merged=append_functions(merged,child_fns);
    }
    path_list_remove(&loading_paths,norm);
    path_list_add(&loaded_paths,norm);
    if(!is_root){
        Function**link=&own;
        while(*link){
            if(!strcmp((*link)->name,"main")){*link=(*link)->next;}
            else link=&(*link)->next;
        }
    }
    *out=append_functions(merged,own);
    return true;
}
static bool load_program(const char*path){
    loaded_paths=NULL;loading_paths=NULL;functions=NULL;struct_decls=NULL;enum_decls=NULL;const_decls=NULL;
    return load_file(path,true,&functions);
}
static bool has_suffix(const char*s,const char*suf){size_t a=strlen(s),b=strlen(suf);return a>=b&&!strcmp(s+a-b,suf);}
static char *default_tke_path(const char*src){size_t n=strlen(src);char*p=malloc(n+5);strcpy(p,src);if(has_suffix(p,".tk"))p[n-3]=0;strcat(p,".tke");return p;}
static bool safe_shell_path(const char*p){const char*bad="\"\n\r$`;&|<>%!^";for(;*p;p++)if(strchr(bad,*p))return false;return true;}
/* Compile the generated C. POSIX starts cc directly, with no shell.
 * Windows still uses system(); safe_shell_path() guards its arguments. */
static int run_cc(const char*in,const char*out){
#ifdef _WIN32
    size_t n=strlen(in)+strlen(out)+128;char*cmd=malloc(n);if(!cmd)return -1;
    snprintf(cmd,n,"cc -std=c11 -O2 -Wall -Wextra -Wpedantic \"%s\" -o \"%s\"",in,out);
    int rc=system(cmd);free(cmd);return rc;
#else
    fflush(NULL);pid_t pid=fork();if(pid<0)return -1;
    if(pid==0){execlp("cc","cc","-std=c11","-O2","-Wall","-Wextra","-Wpedantic",in,"-o",out,(char*)NULL);_exit(127);}
    int st;while(waitpid(pid,&st,0)<0)if(errno!=EINTR)return -1;
    return WIFEXITED(st)?WEXITSTATUS(st):-1;
#endif
}
static int command_build(const char*src,const char*outpath){
    if(!has_suffix(outpath,".tke")){fprintf(stderr,"TK-B001: output filename must end in .tke\n");return 2;}
    if(!safe_shell_path(src)||!safe_shell_path(outpath)){fprintf(stderr,"TK-B001: shell-special characters in paths are not supported\n");return 2;}
    if(!load_program(src))return 1;
    Function*mf=find_function("main");if(!mf){fprintf(stderr,"TK-S001: program must define fn main()\n");return 1;}if(mf->param_count){fprintf(stderr,"TK-B002: native entry fn main() cannot take parameters\n");return 1;}if(strcmp(canon_type(mf->return_type?mf->return_type:"void"),"int")&&strcmp(canon_type(mf->return_type?mf->return_type:"void"),"void")){fprintf(stderr,"TK-B002: native fn main() must return an integer type (for example i32)\n");return 1;}if(!type_check_program())return 1;
    size_t tn=strlen(outpath)+12;char*tmp=malloc(tn);snprintf(tmp,tn,"%s.tkgen.c",outpath);FILE*f=fopen(tmp,"wb");if(!f){fprintf(stderr,"TK-B003: cannot create temporary C source\n");free(tmp);return 2;}
    bool ok=c_emit_program(f);if(fclose(f)!=0)ok=false;if(!ok){fprintf(stderr,"TK-B004: program uses a feature not yet supported by the native backend\n");remove(tmp);free(tmp);return 1;}
    fprintf(stdout,"Tk native build: %s -> %s\n",src,outpath);int rc=run_cc(tmp,outpath);remove(tmp);free(tmp);if(rc!=0){fprintf(stderr,"TK-B005: native C compiler failed (ensure GCC/Clang is installed and on PATH)\n");return 1;}puts("Build successful: native executable created.");return 0;
}

static int command_ast(const char*path){if(!load_program(path))return 1;printf("{\n  \"language\": \"Tk\",\n  \"version\": \"0.3.0\",\n  \"node\": \"Program\",\n  \"functions\": [");bool first=true;for(Function*f=functions;f;f=f->next){printf("%s\n    {\"node\":\"Function\",\"name\":\"%s\",\"parameters\":[",first?"":",",f->name);for(size_t i=0;i<f->param_count;i++)printf("%s{\"name\":\"%s\",\"type\":\"%s\"}",i?",":"",f->params[i],f->types[i]?f->types[i]:"inferred");printf("],\"return_type\":\"%s\"}",f->return_type?f->return_type:"void");first=false;}printf("\n  ]\n}\n");return 0;}

static int run_program(const char*path,bool run){if(!load_program(path))return 1;Function*mainf=find_function("main");if(!mainf){fprintf(stderr,"TK-S001: program must define fn main()\n");return 1;}if(!type_check_program())return 1;if(run){runtime_failed=false;Value result=call_function("main",NULL,0,(Token){0},0);if(runtime_failed)return 1;if(result.kind==V_INT)return (int)(result.i&255);return 0;}size_t fn_count=0;for(Function*f=functions;f;f=f->next)fn_count++;printf("OK: parsed %s (%zu function%s)\n",path,fn_count,fn_count==1?"":"s");return 0;}
static int command_tokens(const char*path){size_t len=0;char*src=read_file(path,&len);if(!src){fprintf(stderr,"TK-I001: cannot read file: %s\n",path);return 2;}Lexer l={src,len,0,1,1,false};for(;;){Token t=next_token(&l);printf("%u:%u %-9s ",t.line,t.col,names[t.kind]);if(t.length)printf("%.*s",(int)t.length,src+t.start);putchar('\n');if(t.kind==TK_EOF)break;}free(src);return l.failed?1:0;}
static void usage(void){puts("Tk bootstrap 0.7.0 (C reference/bootstrap, not the Tk driver)\nUsage:\n  tk --version                 Show compiler version\n  tk keywords                  List the 100 reserved keywords\n  tk keyword <word>            Explain one keyword\n  tk tokens <file.tk>          Print tokens\n  tk check <file.tk>           Parse and type-check\n  tk run <file.tk>             Interpret a Tk program\n  tk ast <file.tk>             Export AST summary\n  tk build <file.tk> [-o x.tke] Build via generated C (old -o syntax)\nNote: the Tk-written driver (0.9.x, build/tk_stage1 or a release tk)\nuses positional output instead: tk build <file.tk> [output].");}
int main(int argc,char**argv){if(argc==2&&!strcmp(argv[1],"keywords"))return command_keywords();if(argc==3&&!strcmp(argv[1],"keyword"))return command_keyword(argv[2]);if(argc==2&&(!strcmp(argv[1],"--version")||!strcmp(argv[1],"-V"))){puts("Tk bootstrap 0.7.0 (C11 bootstrap; 100-word keyword registry; experimental native C backend)");return 0;}if(argc==3&&!strcmp(argv[1],"build")){char*out=default_tke_path(argv[2]);int r=command_build(argv[2],out);free(out);return r;}if(argc==5&&!strcmp(argv[1],"build")&&!strcmp(argv[3],"-o"))return command_build(argv[2],argv[4]);if(argc<3){usage();return 2;}if(!strcmp(argv[1],"tokens"))return command_tokens(argv[2]);if(!strcmp(argv[1],"ast"))return command_ast(argv[2]);if(!strcmp(argv[1],"check"))return run_program(argv[2],false);if(!strcmp(argv[1],"run")){tk_prog_argc=argc-2;tk_prog_argv=argv+2;return run_program(argv[2],true);}usage();return 2;}

