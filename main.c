// nullc: a small c-like compiler 
// @author: ahmad odeh 

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//==============================================================================================================//
//=============================================== TOKENS & LEXER ===============================================//
//==============================================================================================================//
enum token_type_t{
  TOK_EOF, 
  TOK_NUMBER,

  TOK_PLUS,
  TOK_MINUS,
  TOK_STAR,
  TOK_SLASH,
  TOK_PERCENT,
  TOK_ASSIGN,

  TOK_PLUS_ASSIGN,    // +=
  TOK_MINUS_ASSIGN,   // -=
  TOK_STAR_ASSIGN,    // *= 
  TOK_SLASH_ASSIGN,   // /=
  TOK_PERCENT_ASSIGN, // %=


  TOK_BAND_ASSIGN,    // &=
  TOK_BOR_ASSIGN,     // |=
  TOK_BXOR_ASSIGN,    // ^=
  TOK_BNOT_ASSIGN,    // ~=
  TOK_INC,
  TOK_DEC,

  TOK_INT,

  TOK_I8, TOK_I16, TOK_I32,
  TOK_U8, TOK_U16, TOK_U32,
  TOK_BOOL, TOK_CHAR,

  TOK_IDENT,

  TOK_LPAREN,
  TOK_RPAREN,
  TOK_LBRACE,
  TOK_RBRACE,
  TOK_SEMI,
  TOK_COMMA,

  TOK_IF,
  TOK_ELSE,
  TOK_WHL,
  TOK_RET,

  TOK_EQ, // ==
  TOK_NE, // !=
  TOK_LE, // <=
  TOK_LT, // <
  TOK_GE, // >=
  TOK_GT, // >
  
  /*todo: when implementing bitwise op use BITWISE_ as prefix*/
  TOK_AND,  // &&
  TOK_OR,   // ||
  TOK_NOT,  // !

  TOK_BAND, // bitwise and
  TOK_BOR,  // bitwise or
  TOK_BNOT, // bitwise not
  TOK_BXOR, // bitwise xor
  TOK_BLSHIFT, // sll
  TOK_BRSHIFT, // sra (we need the sign)

  TOK_PRINT,
};

struct token_t {
  enum token_type_t type;
  long long num_val; 

  const char* name;
  int len;
};

struct lexer_t {
  const char* src;
  int curr_pos;
};


struct keyword_t {
  const char* name;
  enum token_type_t type;
};

// TODO: adding types 
// i8 u8
// i16 u16
// i32 u32
// char* u8*
//

// lexer helper function
static const struct keyword_t keywords[] = {
  {"print",TOK_PRINT},
  {"int",TOK_INT},
  {"i32",TOK_I32},
  {"i16",TOK_I16},
  {"i8",TOK_I8},
  {"u32",TOK_U32},
  {"u16",TOK_U16},
  {"u8",TOK_U8},
  {"char",TOK_CHAR},
  {"bool",TOK_BOOL},
  {"if",TOK_IF},
  {"else",TOK_ELSE},
  {"while",TOK_WHL},
  {"return",TOK_RET},
};


static int isspace_(int ch) {
    unsigned char c = (unsigned char)ch;
    return c == ' '  ||
           c == '\t' ||
           c == '\n' ||
           c == '\v' ||
           c == '\f' ||
           c == '\r';
}

static int my_isalpha(int c) {
    return ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')) ||  (c == '_');
}

static int my_isalnum(int c) {
    return ((c >= 'A' && c <= 'Z') ||
            (c >= 'a' && c <= 'z') ||
            (c >= '0' && c <= '9') ||
            (c == '_'));
}

static int lookup_keyword(const char* start, unsigned int len) {
  for (unsigned int k = 0; k < sizeof(keywords)/sizeof(keywords[0]); k++) {
    if (strlen(keywords[k].name) == len && strncmp(start ,keywords[k].name,len) == 0) {
      return keywords[k].type;
    }
  }

  return -1;
}

static int isnumber_(int ch) {
  return ch >= '0' && ch <= '9';
}

static struct token_t lex_word(struct lexer_t* lx) {

  struct token_t tok = {0};

  int start = lx->curr_pos;

  while (my_isalnum(lx->src[lx->curr_pos])) lx->curr_pos++;

  int len   = lx->curr_pos - start;
  int type  = lookup_keyword(lx->src + start,len);

  if (-1 == type) {
    tok.type = TOK_IDENT;
    tok.name = start + lx->src;
    tok.len = len;
    return tok;
  }

  tok.type = type;
  return tok;

}


static struct token_t next_token(struct lexer_t* lx) {
    struct token_t tok = {0}; 
    char c = lx->src[lx->curr_pos];
    
    if (c == '\0') {
      tok.type = TOK_EOF;
      return tok;
    }

    if (c == '+') {

      if (lx->src[lx->curr_pos + 1] == '+') {
        lx->curr_pos += 2;
        tok.type = TOK_INC;
        return tok;
      }

      if (lx->src[lx->curr_pos + 1] == '=') {
        lx->curr_pos += 2;
        tok.type = TOK_PLUS_ASSIGN;
        return tok;
      }

      tok.type = TOK_PLUS;
      lx->curr_pos++;
      return tok;
    }

    if (c == '-' ) {

      if (lx->src[lx->curr_pos + 1] == '-') {
        lx->curr_pos += 2;
        tok.type = TOK_DEC;
        return tok;
      }

      if (lx->src[lx->curr_pos + 1] == '=') {
        lx->curr_pos += 2;
        tok.type = TOK_MINUS_ASSIGN;
        return tok;
      }

      tok.type = TOK_MINUS;
      lx->curr_pos++;
      return tok;
    }

    if (c == '*') {
      
      if (lx->src[lx->curr_pos + 1] == '=') {
        lx->curr_pos += 2;
        tok.type = TOK_STAR_ASSIGN;
        return tok;
      }

      tok.type = TOK_STAR;
      lx->curr_pos++;
      return tok;
    }

    if (c == '/') {

      if (lx->src[lx->curr_pos + 1] == '=') {
        lx->curr_pos += 2;
        tok.type = TOK_SLASH_ASSIGN;
        return tok;
      }

      if (lx->src[lx->curr_pos + 1] == '/') {
        while (lx->src[lx->curr_pos] != '\n' && lx->src[lx->curr_pos] != '\0') {
          lx->curr_pos++;
        }

        return next_token(lx);
      }

      tok.type = TOK_SLASH;
      lx->curr_pos++;
      return tok;
    }
    if (c == '%') {

      if (lx->src[lx->curr_pos + 1] == '=') {
        lx->curr_pos += 2;
        tok.type = TOK_PERCENT_ASSIGN;
        return tok;
      }

      tok.type = TOK_PERCENT;
      lx->curr_pos++;
      return tok;
    }

    if (c == '(') {
      tok.type = TOK_LPAREN;
      lx->curr_pos++;
      return tok;
    }

    if (c == ')') {
      tok.type = TOK_RPAREN;
      lx->curr_pos++;
      return tok;
    }

    if (c == '{') {
      tok.type = TOK_LBRACE;
      lx->curr_pos++;
      return tok;
    }

    if (c == '}') {
      tok.type = TOK_RBRACE;
      lx->curr_pos++;
      return tok;
    }

    if (c == ';') {
      tok.type = TOK_SEMI;
      lx->curr_pos++;
      return tok;
    }

    if (',' == c) {
      tok.type = TOK_COMMA;
      lx->curr_pos++;
      return tok;
    }

    if (c == '=') {
      if (lx->src[lx->curr_pos + 1] == '=') {
        tok.type = TOK_EQ;
        lx->curr_pos+=2;
        return tok;
      }
      else {
        fprintf(stderr, "expected '==' or ':=' \n");
        exit(1);
      }
    }

    if (c == ':') {
      if (lx->src[lx->curr_pos +  1] == '=') {
        tok.type = TOK_ASSIGN;
        lx->curr_pos += 2;
        return tok;
      }

      else {
        fprintf(stderr, "expected ':='\n");
        exit(1);
      }
    }

    if (c == '!') {
      if (lx->src[lx->curr_pos + 1] == '=') {
        tok.type = TOK_NE;
        lx->curr_pos +=2;
        return tok;
      }
      else {
        tok.type = TOK_NOT;
        lx->curr_pos++;
        return tok;        
      }
    }


    // chars 
    if (c == '\'') {
      lx->curr_pos++;
      char ch = lx->src[lx->curr_pos];
      long long v;
      
      if (ch == '\0' || ch == '\n') {fprintf(stderr, "lex error : unterminated char literal\n");exit(1);}

      if (ch == '\\') {                       
        lx->curr_pos++;
        char e = lx->src[lx->curr_pos];
        if      (e == 'n')  v = 10;
        else if (e == 't')  v = 9;
        else if (e == '0')  v = 0;
        else if (e == '\\') v = 92;
        else if (e == '\'') v = 39;
        else { fprintf(stderr, "lex error: unknown escape '\\%c'\n", e); exit(1); }
      } else {
        v = (unsigned char)ch;
      }

      lx->curr_pos ++;
      if (lx->src[lx->curr_pos] != '\'') { fprintf(stderr, "lex error: expected closing '\n"); exit(1); }
      lx->curr_pos++;

      tok.type = TOK_NUMBER;
      tok.num_val = v;
      return tok;
    }

    if (c == '&') {
      if (lx->src[lx->curr_pos + 1] == '=') {
        lx->curr_pos += 2;
        tok.type = TOK_BAND_ASSIGN;
        return tok;
      }

      if (lx->src[lx->curr_pos + 1] == '&') {
        tok.type = TOK_AND;
        lx->curr_pos += 2;
        return tok;
      }

      // for now its an error

      else {
        tok.type = TOK_BAND;
        lx->curr_pos ++;
        return tok;
      }
    }


   if (c == '|') {

      if (lx->src[lx->curr_pos + 1] == '=') {
        lx->curr_pos += 2;
        tok.type = TOK_BOR_ASSIGN;
        return tok;
      }

      if (lx->src[lx->curr_pos + 1] == '|') {
        tok.type = TOK_OR;
        lx->curr_pos += 2;
        return tok;
      }

      // for now its an error

      else {
        tok.type = TOK_BOR;
        lx->curr_pos++;
        return tok;
      }
    }
    
    if (c == '~') {
      
      if (lx->src[lx->curr_pos + 1] == '=') {
        lx->curr_pos += 2;
        tok.type = TOK_BNOT_ASSIGN;
        return tok;
      }

      tok.type = TOK_BNOT;
      lx->curr_pos++;
      return tok;
    }

    if (c == '^') {
      
      if (lx->src[lx->curr_pos + 1] == '=') {
        lx->curr_pos += 2;
        tok.type = TOK_BXOR_ASSIGN;
        return tok;
      }

      tok.type = TOK_BXOR;
      lx->curr_pos ++;
      return tok;
    }

    if (c == '<') {
      if (lx->src[lx->curr_pos + 1] == '=') {
        tok.type = TOK_LE;
        lx->curr_pos +=2;
        return tok;
      }

      else if (lx->src[lx->curr_pos + 1] == '<') {
        tok.type = TOK_BLSHIFT;
        lx->curr_pos += 2;
        return tok;
      }

      else {
        tok.type = TOK_LT;
        lx->curr_pos++;
        return tok;
      }
    }

    if (c == '>') {
      if (lx->src[lx->curr_pos + 1] == '=') {
        tok.type = TOK_GE;
        lx->curr_pos+=2;
        return tok;
      }

      else if (lx->src[lx->curr_pos + 1] == '>') {
        tok.type = TOK_BRSHIFT;
        lx->curr_pos += 2;
        return tok;
      }

      else {
        tok.type = TOK_GT;
        lx->curr_pos++;
        return tok;
      }
    }


    if (isnumber_(c)) {
      // for da hex numbers
      if (c == '0' && (lx->src[lx->curr_pos + 1] == 'x' || lx->src[lx->curr_pos + 1] == 'X')) {
        long long res = 0;
        int digits = 0;
        lx->curr_pos += 2;
        for (;;) {
          char cc = lx->src[lx->curr_pos];
          int val = 0;

          if (cc >= '0' && cc <= '9') {
            val = cc - '0';
          }

          else if (cc >= 'A' && cc <= 'F') {
            val = cc - 'A' + 10;
          }

          else if (cc >= 'a' && cc <= 'f') {
            val = cc - 'a' + 10;
          }

          else {
            break;
          }

          res = (res * 16) + val;
          lx->curr_pos++;
          digits++;

        }
        
        if (!digits) {
          fprintf(stderr, "lexer err");
          exit(1);
        }

        if (res > 0xFFFFFFFFLL) { fprintf(stderr, "lex error: number too large\n"); exit(1); } 

        tok.num_val = res;
        tok.type = TOK_NUMBER;
        return tok;
        
      }

      // for binary numbers (unsigned or signed give the same value so revised it later)

      if (c == '0' && (lx->src[lx->curr_pos + 1] == 'b' || lx->src[lx->curr_pos + 1] == 'B')) {
        long long res = 0;
        int digits = 0;
        lx->curr_pos += 2;


        for (;;) {
          char cc = lx->src[lx->curr_pos];

          if (cc == '0' || cc == '1') {
            res = (res << 1) | (cc - '0');
            digits++;
            lx->curr_pos ++;
          }

          else {
            break;
          }
          

        }

        if (!digits) {fprintf(stderr, "lex error: could not read binary number\n");exit(1);}
        if (res > 0xFFFFFFFFLL) {fprintf(stderr, "lex error: number too large\n");exit(1);}
        

        tok.num_val = res;
        tok.type = TOK_NUMBER;

        return tok;


      }

      long long val = 0; 
      while (isnumber_(lx->src[lx->curr_pos])) {

        int c1 = lx->src[lx->curr_pos] - '0';
        val    = val * 10 + c1;
        if (val > 0xFFFFFFFFLL) { fprintf(stderr, "lex error: number too large\n"); exit(1); } 

        lx->curr_pos++;
      }
   
      tok.type = TOK_NUMBER;
      tok.num_val = val;
      return tok;
    }

    if (my_isalpha(c)) {
      return lex_word(lx);
    }

    if (isspace_(c)) {
      lx->curr_pos++;
      return next_token(lx);
    }

    if (c == '#') {
      while (lx->src[lx->curr_pos] != '\n' && lx->src[lx->curr_pos] != '\0') {
        lx->curr_pos++;
      }
      return next_token(lx);
    }
    
    fprintf(stderr, "lex error: unexpected '%c'\n", c);
    exit(1);

}


//==============================================================================================================//
//===============================================     PARSER     ===============================================//
//==============================================================================================================//

//==== types============================================================================== 
enum type_kind_t {
  TY_INT, 
  TY_PTR,
};

struct type_t {
  enum type_kind_t kind;
  int size;
  int is_signed;
  struct type_t* base;
};


static struct type_t ty_i8_  = { TY_INT, 1, 1, NULL };
static struct type_t* ty_i8  = &ty_i8_;
static struct type_t ty_i16_  = { TY_INT, 2, 1, NULL };
static struct type_t* ty_i16  = &ty_i16_;
static struct type_t ty_i32_  = { TY_INT, 4, 1, NULL };
static struct type_t* ty_i32  = &ty_i32_;

static struct type_t ty_u8_  = { TY_INT, 1, 0, NULL };
static struct type_t* ty_u8  = &ty_u8_;
static struct type_t ty_u16_  = { TY_INT, 2, 0, NULL };
static struct type_t* ty_u16  = &ty_u16_;
static struct type_t ty_u32_  = { TY_INT, 4, 0, NULL };
static struct type_t* ty_u32  = &ty_u32_;

static struct type_t ty_bool_ = {TY_INT,1,0,NULL}; // same as u8
static struct type_t* ty_bool  = &ty_bool_;

static struct type_t* ty_int = &ty_i32_;

static struct type_t* ptr_to (struct type_t* base) {
  struct type_t* t = calloc(1, sizeof(struct type_t));

  t->kind = TY_PTR;
  t->base = base;
  t->size = 4;
  t->is_signed = 0; 

  return t;
}


static int is_type_tok(int t) {
  return t == TOK_INT || t == TOK_I8 || t == TOK_I16 || t == TOK_I32 ||
  t == TOK_U8 || t == TOK_U16 || t == TOK_U32 || t == TOK_BOOL || t == TOK_CHAR; 
}

//==== vars ===========================================================================
struct var_t {
  const char* name; // var name
  int len;
  int offset; // -4, -8, bluh, bluh for local
  int init; // for global
  struct type_t* ty;
};


struct func_t {
  const char* name;
  int len;
  struct type_t* ret;
  int nparams;
  struct type_t* params[8];
};

//====== parser main ===================================================================
struct parser_t {
  struct lexer_t lx;
  struct token_t curr;

  struct var_t vars[64];
  int nvars;
  struct var_t globals[64];
  int nglobals;
  struct func_t funcs[64];  
  int nfuncs;               
  struct type_t* cur_ret;  
};

struct var_t* find_var(struct parser_t* p, const char* name, int len) {
  for ( int i = 0; i < p->nvars; i++) {
    if (
      (p->vars[i].len == len) && (strncmp(p->vars[i].name, name, len) == 0)
    ) {
      return &p->vars[i];
    }
  }

  return NULL;
}

struct var_t* find_global(struct parser_t* p, const char* name, int len) {
  for ( int i = 0; i < p->nglobals; i++) {
    if (
      (p->globals[i].len == len) && (strncmp(p->globals[i].name, name, len) == 0)
    ) {
      return &p->globals[i];
    }
  }

  return NULL;
}


int declare_var(struct parser_t* p, const char* name, int len, struct type_t* ty) {
  if (find_var(p,name,len) != NULL) {
    fprintf(stderr,"redeclared var name '%s', use another name\n",name);
    exit(1);
  }

  if (p->nvars == 64) {
    fprintf(stderr,"too many variables\n");
    exit(1);
  }

  int offset = -4 * (p->nvars + 1) - 8; // fuck my life
  p->vars[p->nvars].name = name;
  p->vars[p->nvars].len = len;
  p->vars[p->nvars].offset = offset;
  p->vars[p->nvars].ty = ty;

  p->nvars++;
  return offset;
}

int declare_global(struct parser_t* p, const char* name, int len, int init, struct type_t* ty) {
  if (find_global(p,name,len) != NULL) {
    fprintf(stderr,"redeclared var name '%s', use another name\n",name);
    exit(1);
  }

  if (p->nglobals == 64) {
    fprintf(stderr,"too many globals\n");
    exit(1);
  }

  p->globals[p->nglobals].name = name;
  p->globals[p->nglobals].len = len;
  p->globals[p->nglobals].init = init;
  p->globals[p->nglobals].ty = ty;

  p->nglobals++;
  return init;
}


//=== AST ============================================================================
enum node_type_t {
  NODE_NUM,
  NODE_ADD,
  NODE_SUB,
  NODE_MUL,
  NODE_DIV,
  NODE_NEG,
  NODE_MOD,
  NODE_GT,
  NODE_GE,
  NODE_LT,
  NODE_LE,
  NODE_EQ,
  NODE_NE,
  NODE_PRINT,
  NODE_VAR,
  NODE_GVAR,
  NODE_ASSIGN,
  NODE_DEREF,
  NODE_IF,
  NODE_WHL,
  NODE_AND,
  NODE_OR,
  NODE_ADDR,
  NODE_NOT,
  NODE_BAND,
  NODE_BOR,
  NODE_BXOR,
  NODE_BNOT,
  NODE_SLL, // shift left
  NODE_SRA, // shift right
  NODE_FUNC,
  NODE_CALL,
  NODE_RET,
  NODE_BLOCK,
  NODE_CAST,
};

struct node_t {
  enum node_type_t type;
  struct node_t* next;
  struct type_t* ty;
  union {
    long long num_val;    // when type = node num
    int offset; // when type is var
    struct { struct node_t *left, *right; } ;
    struct { struct node_t *cond, *then, *els; }; // left is cond, r is stmt, and els is else
    struct { struct node_t *wcond, *stmts; }; // while
    struct { const char* gname; int glen; };   // global variable
    struct { struct node_t* funblock; const char* fname; int flen; int nlocal; int nparam;}; 
    struct { struct node_t* args; int nargs; const char* cname; int clen;};
  };
};

// parse functions defs
static struct node_t* new_arith(struct node_t* l, struct node_t* r, enum node_type_t t);
static struct node_t* new_bin(struct node_t* l, struct node_t* r,enum node_type_t t);
static struct node_t* new_num(long long val);
static struct node_t* new_var(int offset,struct type_t* ty);
static struct node_t* new_if(struct node_t* cond, struct node_t* stmt, struct node_t* els);
static struct node_t* new_while(struct node_t* cond, struct node_t* stmts);
static struct node_t* new_function(struct node_t* bl, const char* name, int len, int n1, int nparams);
static struct node_t* new_call(const char* name , int len, struct node_t* args, int nargs);

static int size_of(struct type_t* t);
static struct node_t* parse_assign_value(struct parser_t* p, struct node_t* target);
static int same_type(struct type_t* t1,struct type_t* t2);
static void expect(struct parser_t* p,enum token_type_t t ,const char* msg);
static void advance(struct parser_t* p);

static struct node_t* parse_and(struct parser_t* p);

static struct node_t* parse_band(struct parser_t* p);
static struct node_t* parse_bor(struct parser_t* p);
static struct node_t* parse_bxor(struct parser_t* p);
static struct node_t* parse_shift(struct parser_t* p);

static struct type_t* parse_type (struct parser_t* p);

static struct node_t* parse_or(struct parser_t* p);
static struct node_t* parse_top_lvl(struct parser_t* p);
static struct node_t* parse_func_rest(struct parser_t* p, const char* fname, const int tlen, struct type_t* ret);
static struct node_t* parse_factor (struct parser_t* p) ;
static struct node_t* parse_term(struct parser_t* p);
static struct node_t* parse_add(struct parser_t* p) ;
static struct node_t* parse_relational(struct parser_t* p);
static struct node_t* parse_equality(struct parser_t* p);
static struct node_t* parse_expr(struct parser_t* p);
static struct node_t* parse_stmt(struct parser_t* p);
static struct node_t* parse_program(struct parser_t* p);
static struct node_t* parse_stmt_list(struct parser_t* p, enum token_type_t stop);
static struct node_t* parse_args(struct parser_t* p, int* args);
static void check_assign(struct type_t* target, struct node_t* value);
static struct node_t* make_call(struct parser_t* p, const char* name, int len, struct node_t* args, int nargs);

static int size_of(struct type_t* t) {
  return t->size;
}

static int same_type(struct type_t* t1,struct type_t* t2) {
  if (t1->kind != t2->kind) return 0;
  if (t1->kind == TY_PTR)   return same_type(t1->base,t2->base);
  return t1 == t2;
}

static struct type_t* parse_type (struct parser_t* p) {
 // expect(p,TOK_INT,"expected 'int'");
 if (!is_type_tok(p->curr.type)) {
  fprintf(stderr, "parse error: expected a type\n");
  exit(1);
 }

  struct type_t* t = ty_int;
  switch(p->curr.type) {
    case TOK_INT:
    case TOK_I32: t = ty_i32; break;
    case TOK_I16: t = ty_i16; break;
    case TOK_I8: t = ty_i8;   break;
    case TOK_U32: t = ty_u32; break;
    case TOK_U16: t = ty_u16; break;
    case TOK_CHAR: 
    case TOK_U8: t = ty_u8;   break;
    case TOK_BOOL: t = ty_bool; break;
    default: break;
  }

  advance(p);

  // self note: this is for evil ptrs like int *******fuck me;
  while (p->curr.type == TOK_STAR) {
    advance(p);
    t = ptr_to(t);
  }

  return t;
}

static struct node_t* new_gvar(const char* name, int len,struct type_t* ty) {
  struct node_t* n = calloc(1, sizeof(struct node_t));
  n->type  = NODE_GVAR;
  n->gname = name;
  n->glen  = len;
  n->ty    = ty;

  return n;
}

static struct node_t* new_bin(struct node_t* l, struct node_t* r,enum node_type_t t) {
  struct node_t* n = calloc(1, sizeof(struct node_t));
  n->type = t;
  n->left = l;
  n->right = r;
  n->ty = ty_int;

  return n;
}

static int is_lit(struct node_t* n) {
  return n->type == NODE_NUM;
}

static int lit_fits(long long v, struct type_t* t) {
  if (t->kind == TY_PTR) return v == 0;
  if (t == ty_bool)      return v == 0 || v == 1;
  int bits = t->size * 8;
  if (t->is_signed) return v >= -(1LL << (bits - 1)) && v <= (1LL << (bits - 1)) - 1;
  return v >= 0 && v <= (1LL << bits) - 1;
}

static void check_lit(long long v, struct type_t* t) {
  if (!lit_fits(v, t)) {
    fprintf(stderr, "parse error: literal %lld does not fit the type\n", v);
    exit(1);
  }
}

static struct node_t* fold(struct node_t* l, struct node_t* r, enum node_type_t t) {
  if (!is_lit(l) || (r && !is_lit(r))) return NULL;
  long long a = l->num_val, b = r ? r->num_val : 0, v;
  switch (t) {
    case NODE_NEG:  v = -a; break;
    case NODE_BNOT: v = ~a; break;
    case NODE_ADD:  v = a + b; break;
    case NODE_SUB:  v = a - b; break;
    case NODE_MUL:  if (__builtin_mul_overflow(a, b, &v)) v = 1LL << 40; break;
    case NODE_DIV:  if (b == 0) return NULL; v = a / b; break;
    case NODE_MOD:  if (b == 0) return NULL; v = a % b; break;
    case NODE_BAND: v = a & b; break;
    case NODE_BOR:  v = a | b; break;
    case NODE_BXOR: v = a ^ b; break;
    case NODE_SLL:  if (b < 0 || b > 32) return NULL; v = a << b; break;
    case NODE_SRA:  if (b < 0 || b > 32) return NULL; v = a >> b; break;
    default: return NULL;
  }
  if (v < -(1LL << 32) || v > 0xFFFFFFFFLL) {
    fprintf(stderr, "parse error: constant overflow\n");
    exit(1);
  }
  return new_num(v);
}


static struct node_t* new_arith(struct node_t* l, struct node_t* r, enum node_type_t t) {
  struct node_t* f = fold(l, r, t);
  if (f) return f;

  if (l->ty->kind != TY_INT || (r && r->ty->kind != TY_INT)) {
    fprintf(stderr, "parse error: invalid operands (pointer)\n");
    exit(1);
  }

  struct type_t* ty;
  if (!r || t == NODE_SLL || t == NODE_SRA) {
    ty = is_lit(l) ? ty_int : l->ty;
  } else if (is_lit(l)) {
    check_lit(l->num_val, r->ty);
    ty = r->ty;
  } else if (is_lit(r)) {
    check_lit(r->num_val, l->ty);
    ty = l->ty;
  } else if (!same_type(l->ty, r->ty)) {
    fprintf(stderr, "parse error: type mismatch, mixing types needs a cast\n");
    exit(1);
  } else {
    ty = l->ty;
  }

  if (ty == ty_bool && t != NODE_BAND && t != NODE_BOR && t != NODE_BXOR) {
    fprintf(stderr, "parse error: arithmetic on bool\n");
    exit(1);
  }

  struct node_t* n = new_bin(l, r, t);
  n->ty = ty;
  return n;
}

static struct node_t* new_cmp(struct node_t* l, struct node_t* r, enum node_type_t t) {
  int lp = l->ty->kind == TY_PTR, rp = r->ty->kind == TY_PTR;
  if (lp || rp) {
    int ok = (lp && rp && same_type(l->ty, r->ty)) ||
             (lp && is_lit(r) && r->num_val == 0) ||
             (rp && is_lit(l) && l->num_val == 0);
    if (!ok) { fprintf(stderr, "parse error: type mismatch in comparison\n"); exit(1); }
  } else if (is_lit(l) && !is_lit(r)) {
    check_lit(l->num_val, r->ty);
  } else if (is_lit(r) && !is_lit(l)) {
    check_lit(r->num_val, l->ty);
  } else if (!is_lit(l) && !same_type(l->ty, r->ty)) {
    fprintf(stderr, "parse error: type mismatch in comparison, use a cast\n");
    exit(1);
  }
  struct node_t* n = new_bin(l, r, t);
  n->ty = ty_bool;
  return n;
}


static struct node_t* new_logic(struct node_t* l, struct node_t* r, enum node_type_t t) {
  struct node_t* n = new_bin(l, r, t);
  n->ty = ty_bool;
  return n;
}

static struct node_t* parse_args(struct parser_t* p, int* args) {
  advance(p);

  struct node_t* head = NULL;
  struct node_t* tail = NULL;
  *args = 0;

  if (p->curr.type != TOK_RPAREN) {
    for (;;) {
      struct node_t* a = parse_expr(p);
      if (!head) head = a;
      else tail->next = a;
      tail = a;
      (*args)++;

      if (p->curr.type == TOK_COMMA) {
        advance(p);
        continue;
      }
      break;
    }
  }
  expect(p,TOK_RPAREN,"expected ')'");
  if (*args > 8) {
    fprintf(stderr, "too many args (max 8)\n");
    exit(1);
  }
    return head;

}

static struct node_t* new_call(const char* name , int len, struct node_t* args, int nargs) {
  struct node_t* node = calloc(1, sizeof(struct node_t));
  node->type  = NODE_CALL;
  node->cname = name;
  node->clen  = len;
  node->args  = args;
  node->nargs = nargs;
  node->ty    = ty_int;

  return node;
}


static struct node_t* make_call(struct parser_t* p, const char* name, int len, struct node_t* args, int nargs) {
  struct node_t* n = new_call(name, len, args, nargs);
  for (int i = 0; i < p->nfuncs; i++) {
    struct func_t* f = &p->funcs[i];
    if (f->len != len || strncmp(f->name, name, len) != 0) continue;
    if (f->nparams != nargs) {
      fprintf(stderr, "parse error: '%.*s' expects %d arguments, got %d\n", len, name, f->nparams, nargs);
      exit(1);
    }
    int k = 0;
    for (struct node_t* a = args; a != NULL; a = a->next) check_assign(f->params[k++], a);
    n->ty = f->ret;
    break;
  }
  return n;
}

static struct node_t* new_num(long long val) { 
  struct node_t* n = calloc(1,sizeof(struct node_t));
  n->type = NODE_NUM;
  n->num_val = val;
  n->ty = ty_int;

  return n;
}

static struct node_t* new_if(struct node_t* cond, struct node_t* then, struct node_t* els) {
  struct node_t* n = calloc(1, sizeof(struct node_t));
  n->type = NODE_IF;
  n->cond = cond;
  n->then = then;
  n->els  = els;

  return n;
}


static struct node_t* new_function(struct node_t* bl, const char* name, int len, int n1,int nparams) {
  struct node_t* n = calloc(1,sizeof(struct node_t));

  n->type = NODE_FUNC;
  n->funblock = bl;
  n->fname = name;
  n->flen = len;
  n->nlocal = n1;
  n->nparam = nparams;

  return n;
}



static struct node_t* new_while(struct node_t* cond, struct node_t* stmts) {
  struct node_t* n = calloc(1, sizeof(struct node_t));

  n->type = NODE_WHL;
  n->cond = cond;
  n->stmts = stmts;

  return n;

}


static struct node_t* new_var(int offset,struct type_t* ty) {
  struct node_t* n = calloc(1, sizeof(struct node_t));
  n->offset = offset;
  n->type = NODE_VAR;
  n->ty = ty;

  return n;
}


static void advance(struct parser_t* p) {
  p->curr = next_token(&(p->lx));

}

static void expect(struct parser_t* p,enum token_type_t t, const char* msg){
  if (p->curr.type != t) {
    fprintf(stderr, "%s\n",msg);
    exit(1);
  }
  advance(p);
}

static struct node_t* parse_func_rest(struct parser_t* p, const char* tname , int tlen, struct type_t* ret) { 

  expect(p, TOK_LPAREN, "expected '('");
  p->nvars = 0;
  int nparams = 0;

  if (p->curr.type != TOK_RPAREN) {
    for (;;) {
      struct type_t* ty = parse_type(p);
      if (p->curr.type != TOK_IDENT) {
        fprintf(stderr, "expected parameter name\n");
        exit(1);
      }
      declare_var(p, p->curr.name, p->curr.len, ty);   // the PARAMETER's name
      advance(p);                                  // consume it
      nparams++;
      if (p->curr.type == TOK_COMMA) { advance(p); continue; }
      break;
    }
  }

  expect(p, TOK_RPAREN, "expected ')'");


  if (nparams > 8) { fprintf(stderr, "too many params (max 8)\n"); exit(1); }
  if (p->nfuncs == 64) { fprintf(stderr, "too many functions\n"); exit(1); }
  for (int i = 0; i < p->nfuncs; i++) {
    if (p->funcs[i].len == tlen && strncmp(p->funcs[i].name, tname, tlen) == 0) {
      fprintf(stderr, "redefined function '%.*s'\n", tlen, tname);
      exit(1);
    }
  }
  struct func_t* f = &p->funcs[p->nfuncs++];
  f->name = tname;
  f->len = tlen;
  f->ret = ret;
  f->nparams = nparams;
  for (int i = 0; i < nparams; i++) f->params[i] = p->vars[i].ty;
  p->cur_ret = ret;

  if (p->curr.type != TOK_LBRACE) {
    fprintf(stderr,"expected '{'\n");
    exit(1);
  }
  struct node_t* bdy = parse_stmt(p);

  return new_function(bdy, tname, tlen, p->nvars,nparams);

  

}

static struct node_t* parse_top_lvl(struct parser_t* p) {
  struct type_t* ty = parse_type(p);

  if (p->curr.type != TOK_IDENT) {
    fprintf(stderr, "expected function name\n");
    exit(1);
  }

  const char* tname = p->curr.name;
  int tlen = p->curr.len;
  advance(p);

  // means a function
  if (p->curr.type == TOK_LPAREN) {
    return parse_func_rest(p,tname,tlen,ty); 
  }

  if (p->curr.type != TOK_ASSIGN && p->curr.type != TOK_SEMI) {
    fprintf(stderr, "parse error: expected '(' or ';' after '%.*s'\n", tlen, tname);
    exit(1);
  }

  int value = 0;

  // global var
  if (p->curr.type == TOK_ASSIGN) {
    advance(p);
    int sign = 1;

    if (p->curr.type == TOK_MINUS) {sign = -1;advance(p);}
    if (p->curr.type != TOK_NUMBER) {fprintf(stderr,"parse error: global initializer must be a constant\n");exit(1);}

    check_lit(sign * p->curr.num_val, ty);
    value = (int)(sign * p->curr.num_val); 
    advance(p);
    if (p->curr.type != TOK_SEMI && !is_type_tok(p->curr.type)  && p->curr.type != TOK_EOF) {fprintf(stderr,"parse error: global initializer must be a constant\n");exit(1);}

  }
  expect(p,TOK_SEMI,"expected ';'");
  declare_global(p, tname, tlen, value, ty);

  return NULL;

}

static struct node_t* parse_factor (struct parser_t* p) {
  if (p->curr.type == TOK_NUMBER) {
    struct node_t* n = new_num(p->curr.num_val);
    advance(p);
    return n;
  }

  if (p->curr.type == TOK_IDENT) {
    const char* tname = p->curr.name;
    int tlen = p->curr.len;
    advance(p);                                   // consume the name

    if (p->curr.type == TOK_LPAREN) {
      int n;
      struct node_t* args = parse_args(p, &n);
      return make_call(p, tname, tlen, args, n); 
    }

    struct var_t* v = find_var(p, tname, tlen);
    if (v) return new_var(v->offset,v->ty);
    struct var_t* g = find_global(p, tname, tlen);
    if (g) return new_gvar(tname, tlen, g->ty);

    fprintf(stderr, "parse error: undeclared variable '%.*s'\n", tlen, tname);
    exit(1);

  }

  if (p->curr.type == TOK_MINUS) {
    advance(p);
    struct node_t* child = parse_factor(p);
    
    return new_arith(child, NULL, NODE_NEG); 
  }

  if (p->curr.type == TOK_NOT) {
    advance(p);
    struct node_t* child = parse_factor(p);

    return new_logic(child, NULL, NODE_NOT);
  }

  if (p->curr.type == TOK_BNOT) {
    advance(p);
    struct node_t* child = parse_factor(p);
    return new_arith(child,NULL,NODE_BNOT); 
  }

  if (p->curr.type == TOK_LPAREN) {
    advance(p);

   
    if (is_type_tok(p->curr.type)) {
      struct type_t* ty = parse_type(p);
      expect(p, TOK_RPAREN, "expected ')' after cast type");
      struct node_t* child = parse_factor(p);
      struct node_t* c = new_bin(child, NULL, NODE_CAST);
      c->ty = ty;
      return c;
    }

    struct node_t* n = parse_expr(p);
    if (p->curr.type != TOK_RPAREN) {
      fprintf(stderr,"expected ')'\n");
      exit(1);
    }
    advance(p);
    return n;
  }

  if (p->curr.type == TOK_STAR) {                  // *e
    advance(p);
    struct node_t* child = parse_factor(p);
    if (child->ty->kind != TY_PTR) {
      fprintf(stderr, "parse error: cannot dereference a non-pointer\n");
      exit(1);
    }
    struct node_t* n = new_bin(child, NULL, NODE_DEREF);
    n->ty = child->ty->base;                       // *(int*) is int
    return n;
  }

  if (p->curr.type == TOK_BAND) {                  // &e
    advance(p);
    struct node_t* child = parse_factor(p);
    if (child->type != NODE_VAR && child->type != NODE_GVAR && child->type != NODE_DEREF) {
      fprintf(stderr, "parse error: cannot take the address of this expression\n");
      exit(1);
    }
    struct node_t* n = new_bin(child, NULL, NODE_ADDR);
    n->ty = ptr_to(child->ty);                 // &(int) is int*
    return n;
  }

  fprintf(stderr,"expected '(' or a number\n");
  exit(1);

}


static struct node_t* make_add(struct node_t* l, struct node_t* r) {
  if (l->ty->kind == TY_INT && r->ty->kind == TY_INT) return new_arith(l, r, NODE_ADD);
  if (l->ty->kind == TY_INT && r->ty->kind == TY_PTR) { struct node_t* t = l; l = r; r = t; }
  if (r->ty->kind == TY_PTR) {
    fprintf(stderr, "parse error: cannot add two pointers\n");
    exit(1);
  }
  struct node_t* scaled = new_bin(r, new_num(size_of(l->ty->base)), NODE_MUL);
  struct node_t* n = new_bin(l, scaled, NODE_ADD);
  n->ty = l->ty;
  return n;
}

static struct node_t* make_sub(struct node_t* l, struct node_t* r) {
  if (l->ty->kind == TY_INT && r->ty->kind == TY_INT) return new_arith(l, r, NODE_SUB);
  if (l->ty->kind == TY_INT && r->ty->kind == TY_PTR) {
    fprintf(stderr, "parse error: cannot subtract a pointer from an int\n");
    exit(1);
  }
  if (r->ty->kind == TY_INT) {
    struct node_t* scaled = new_bin(r, new_num(size_of(l->ty->base)), NODE_MUL);
    struct node_t* n = new_bin(l, scaled, NODE_SUB);
    n->ty = l->ty;
    return n;
  }
  struct node_t* bytes = new_bin(l, r, NODE_SUB);
  return new_bin(bytes, new_num(size_of(l->ty->base)), NODE_DIV);
}

static struct node_t* parse_assign_value(struct parser_t* p, struct node_t* target) {
  enum token_type_t op = p->curr.type;

  if (op == TOK_ASSIGN) {
    advance(p);
    return parse_expr(p);
  }

  if (op == TOK_INC) { advance(p); return make_add(target, new_num(1)); }
  if (op == TOK_DEC) { advance(p); return make_sub(target, new_num(1)); }

  if (op != TOK_PLUS_ASSIGN && op != TOK_MINUS_ASSIGN && op != TOK_STAR_ASSIGN &&
      op != TOK_SLASH_ASSIGN && op != TOK_PERCENT_ASSIGN && op != TOK_BAND_ASSIGN &&
      op != TOK_BOR_ASSIGN && op != TOK_BXOR_ASSIGN) {
    fprintf(stderr, "expected ':='\n");
    exit(1);
  }

  advance(p);
  struct node_t* r = parse_expr(p);

  switch (op) {
    case TOK_PLUS_ASSIGN:    return make_add(target, r);
    case TOK_MINUS_ASSIGN:   return make_sub(target, r);
    case TOK_STAR_ASSIGN:    return new_arith(target, r, NODE_MUL);
    case TOK_SLASH_ASSIGN:   return new_arith(target, r, NODE_DIV);
    case TOK_PERCENT_ASSIGN: return new_arith(target, r, NODE_MOD);
    case TOK_BAND_ASSIGN:    return new_arith(target, r, NODE_BAND);
    case TOK_BOR_ASSIGN:     return new_arith(target, r, NODE_BOR);
    default:                 return new_arith(target, r, NODE_BXOR);
  }
}

static void check_assign(struct type_t* target, struct node_t* value) {
  if (same_type(target, value->ty)) return;
  if (target->kind == TY_PTR && value->type == NODE_NUM && value->num_val == 0) return;
  if (target->kind == TY_INT && is_lit(value)) { check_lit(value->num_val, target); return; }
  fprintf(stderr, "parse error: type mismatch\n");
  exit(1);
}

static struct node_t* parse_term(struct parser_t* p) {
  struct node_t* left = parse_factor(p);
  while (p->curr.type == TOK_STAR || p->curr.type == TOK_SLASH || p->curr.type == TOK_PERCENT) {
    enum token_type_t op = p->curr.type;
    advance(p);

    struct node_t* right = parse_factor(p);
    if (op == TOK_STAR)     left = new_arith(left,right,NODE_MUL);
    if (op == TOK_SLASH)    left = new_arith(left,right,NODE_DIV);
    if (op == TOK_PERCENT)  left = new_arith(left,right,NODE_MOD);
  }

  return left;
}

static struct node_t* parse_add(struct parser_t* p) {
  struct node_t* left = parse_term(p);

  while (
    p->curr.type == TOK_PLUS  || 
    p->curr.type == TOK_MINUS 
  ) {

    

    enum token_type_t op = p->curr.type;
    advance(p);

    struct node_t* right = parse_term(p);
    if (op == TOK_PLUS)  left = make_add(left,right);
    if (op == TOK_MINUS) left = make_sub(left,right);
    

  }


  return left;
}

static struct node_t* parse_shift(struct parser_t* p) {
  struct node_t* left = parse_add(p);

  while (
    p->curr.type == TOK_BRSHIFT  || 
    p->curr.type == TOK_BLSHIFT 
  ) {

    

    enum token_type_t op = p->curr.type;
    advance(p);

    struct node_t* right = parse_add(p);
    if (op == TOK_BRSHIFT)  left = new_arith(left,right,NODE_SRA);
    if (op == TOK_BLSHIFT) left = new_arith(left,right,NODE_SLL);
    

  }


  return left;
}

static struct node_t* parse_band(struct parser_t* p) {
  struct node_t* left = parse_shift(p);
  
  while (p->curr.type == TOK_BAND) {
    advance(p);
    struct node_t* r = parse_shift(p);
    left = new_arith(left, r, NODE_BAND);
  }

  return left;
}

static struct node_t* parse_bor(struct parser_t* p) {
  struct node_t* left = parse_bxor(p);
  
  while (p->curr.type == TOK_BOR) {
    advance(p);
    struct node_t* r = parse_bxor(p);
    left = new_arith(left, r, NODE_BOR);
  }

  return left;
}
static struct node_t* parse_bxor(struct parser_t* p) {
    struct node_t* left = parse_band(p);
  
  while (p->curr.type == TOK_BXOR) {
    advance(p);
    struct node_t* r = parse_band(p);
    left = new_arith(left, r, NODE_BXOR);
  }

  return left;
}

static struct node_t* parse_equality(struct parser_t* p) {
  struct node_t* left = parse_relational(p);

  while (p->curr.type == TOK_EQ || p->curr.type == TOK_NE) {
    enum token_type_t op = p->curr.type;
    advance(p);
    struct node_t* right = parse_relational(p);
    if (op == TOK_EQ) left = new_cmp(left,right,NODE_EQ);
    if (op == TOK_NE) left = new_cmp(left,right,NODE_NE);
  }

  return left;
}

static struct node_t* parse_relational(struct parser_t* p) {
  struct node_t* left = parse_bor(p);

  while (
    p->curr.type == TOK_GT ||
    p->curr.type == TOK_GE ||
    p->curr.type == TOK_LT ||
    p->curr.type == TOK_LE 
  ) 
  {
    enum token_type_t op = p->curr.type;
    advance(p);
    struct node_t* right = parse_bor(p);
    if (op == TOK_GT) left = new_cmp(left,right,NODE_GT);
    if (op == TOK_GE) left = new_cmp(left,right,NODE_GE);
    if (op == TOK_LT) left = new_cmp(left,right,NODE_LT);
    if (op == TOK_LE) left = new_cmp(left,right,NODE_LE);
  }

  return left;
}

static struct node_t* parse_stmt_list(struct parser_t* p, enum token_type_t stop) {
  struct node_t* head = NULL;
  struct node_t* tail = NULL;

  struct node_t* s = NULL;

  while (p->curr.type != stop) {
    if (p->curr.type == TOK_EOF) {
      fprintf(stderr,"parse error: expected '}'\n");
      exit(1);
    }

    s = parse_stmt(p);

    if (!head) head = s;
    else tail->next = s;
    tail = s;

  }

  return head;
}


static struct node_t* parse_program(struct parser_t* p) {
  struct node_t* head = NULL;
  struct node_t* tail = NULL;

  struct node_t* s = NULL;


  while (p->curr.type != TOK_EOF) {
    s = parse_top_lvl(p);
    if (!s) continue;
    if (!head) head = s;
    else tail->next = s;
    tail = s;
  }

  return head;
}

static struct node_t* parse_stmt(struct parser_t* p) {

  if (p->curr.type == TOK_PRINT) {
      expect(p,TOK_PRINT,"expected print");
      expect(p,TOK_LPAREN,"expected '('");
      struct node_t* v = parse_expr(p);
      expect(p,TOK_RPAREN,"expected ')'");
      expect(p,TOK_SEMI,"expected ';'");
      return new_bin(v,NULL,NODE_PRINT);
  }

  if (p->curr.type == TOK_LBRACE) {
    advance(p);
    struct node_t* body = parse_stmt_list(p,TOK_RBRACE);
    expect(p,TOK_RBRACE,"'}'");
    return new_bin(body,NULL,NODE_BLOCK);
  }

  if (p->curr.type == TOK_IF) {
    advance(p);
    expect(p,TOK_LPAREN,"expected '(' after if\n");
    struct node_t* cond = parse_expr(p);
    expect(p,TOK_RPAREN,"expected ')' after if\n");
    struct node_t* stmt = parse_stmt(p);
    struct node_t* els  = NULL;

    if (p->curr.type == TOK_ELSE) {
      advance(p);
      els = parse_stmt(p);
      
    }

    return new_if(cond,stmt,els);
  }

  if (p->curr.type == TOK_RET) {
    advance(p);
    struct node_t* val = parse_expr(p);
    expect(p,TOK_SEMI,"expected ';'");
    check_assign(p->cur_ret, val);
    return new_bin(val,NULL,NODE_RET);
  }

  if (p->curr.type == TOK_WHL) {
    advance(p);
    expect(p,TOK_LPAREN,"expected '(' after while\n");
    struct node_t* cond = parse_expr(p);
    expect(p,TOK_RPAREN,"expected ')' after while\n");
    struct node_t* stmt = parse_stmt(p);

    return new_while(cond,stmt);
  }

  if (is_type_tok(p->curr.type)) {
    struct type_t* ty = parse_type(p);
    if (p->curr.type != TOK_IDENT) {
      fprintf(stderr,"expected variable name\n");
      exit(1);
    }

    const char* name = p->curr.name;
    int len = p->curr.len;
    advance(p);
    expect(p,TOK_ASSIGN, "expected ':='");
    struct node_t* value = parse_expr(p);
    check_assign(ty, value);
    int offset = declare_var(p,name,len,ty);
    expect(p,TOK_SEMI, "expected ';'");

    return new_bin(new_var(offset,ty),value,NODE_ASSIGN);

  }

  if (p->curr.type == TOK_STAR) {
    struct node_t* target = parse_factor(p);
    struct node_t* v = parse_assign_value(p, target);
    expect(p,TOK_SEMI, "expected ';'");
    check_assign(target->ty, v);

    return new_bin(target,v,NODE_ASSIGN);
  }

  if (p->curr.type == TOK_IDENT) {
    const char* tname = p->curr.name;
    int tlen = p->curr.len;
    advance(p);                                   // consume the name

    if (p->curr.type == TOK_LPAREN) {
      int n;
      struct node_t* args = parse_args(p, &n);
      expect(p, TOK_SEMI, "expected ';'");
      return make_call(p, tname, tlen, args, n);
    }

    struct node_t* target;
    struct var_t* v = find_var(p, tname, tlen);
    struct var_t* g = find_global(p, tname, tlen);
    if (v) target = new_var(v->offset,v->ty);
    else if (g) target = new_gvar(tname, tlen, g->ty);
    else {
      fprintf(stderr, "parse error: undeclared variable '%.*s'\n", tlen, tname);
      exit(1);
    }
    struct node_t* value = parse_assign_value(p, target);
    expect(p, TOK_SEMI, "expected ';'");
    check_assign(target->ty, value);
    return new_bin(target, value, NODE_ASSIGN);
  }

  fprintf(stderr, "parse error: expected a statement\n");
  exit(1);

}


static struct node_t* parse_and(struct parser_t* p) {
  struct node_t* left = parse_equality(p);

  while (p->curr.type == TOK_AND) {
    advance(p);
    struct node_t* right = parse_equality(p);
    left = new_logic(left, right, NODE_AND);
  }

  return left;
}

static struct node_t* parse_or (struct parser_t* p) {
  struct node_t* left = parse_and(p);

  while (p->curr.type == TOK_OR) {
    advance(p);
    struct node_t* right = parse_and(p);
    left = new_logic(left , right , NODE_OR);
  }

  return left;
}


static struct node_t* parse_expr(struct parser_t* p) {
  return parse_or(p);
}



//==============================================================================================================//
//===============================================     EMITTER    ===============================================//
//==============================================================================================================//

// emitters helpers
// returns "lb", "lbu", "lh", "lhu" or "lw"
static const char* load_ins(struct type_t* t)  { 
  if (t->is_signed) {
    switch (t->size) {
      case 1: return "lb";
      case 2: return "lh";
      case 4: return "lw";
      default: fprintf(stderr, "super duper error go fuck urself ahmad\n"); exit(1);
    }
  }

  else {
    switch (t->size) {
      case 1: return "lbu";
      case 2: return "lhu";
      case 4: return "lw"; // well its stay the same signed or unsigned but what the fuck lol
      default: fprintf(stderr, "super duper error go fuck urself ahmad\n"); exit(1);
    }
  }
}

// returns "sb" "sh" "sw"
static const char* store_ins(struct type_t* t) { 
  switch (t->size) {
    case 1: return "sb";
    case 2: return "sh";
    case 4: return "sw";
    default: fprintf(stderr, "super duper error go fuck urself ahmad\n"); exit(1);
  }
}  

static int is_unsigned(struct type_t* t) {
  return t->kind == TY_PTR || (t->size == 4 && !t->is_signed);
}

static void emit_trunc(struct type_t* t) {
  if (t->kind != TY_INT || t->size == 4) return;
  if (t == ty_bool) { printf("snez a0, a0\n"); return; }
  int sh = 32 - 8 * t->size;
  if (!t->is_signed && t->size == 1) { printf("andi a0, a0, 255\n"); return; }
  printf("slli a0, a0, %d\n", sh);
  printf("%s a0, a0, %d\n", t->is_signed ? "srai" : "srli", sh);
}


static int label_count = 0;
static const char* cur_fname;
static int cur_flen;

static void emit_init(struct parser_t* p) {
  printf("# nullC rv32 code\n");

  printf(".data\n");
  for (int i = 0; i < p->nglobals; i++) {
    printf("%.*s: .word %d\n",p->globals[i].len, p->globals[i].name,p->globals[i].init);
  }

  printf(".text\n");
  printf("_start:\n");
  printf("jal ra, main\n");
  printf("li a7, 10\n");
  printf("ecall\n");
}

static void emit_pop() {
  printf("lw t1, 0(sp)\n");
  printf("addi sp, sp, 4\n");
}

static void emit_push() {
  printf("addi sp, sp, -4\n");
  printf("sw a0, 0(sp)\n"); // push
  
}

static void emit_expr(struct node_t* n);
static void emit_bin(struct node_t* n) {
    emit_expr(n->left);
    emit_push();
    emit_expr(n->right);
    emit_pop();
}
static void emit_expr(struct node_t* n) {

  
  if (n->type == NODE_NUM) {
    printf("li a0,%d\n",(int)n->num_val);
    return;
  }

  if (n->type == NODE_NEG) {
    emit_expr(n->left);
    printf("sub a0, zero, a0\n");
    emit_trunc(n->ty);
    return;
  }

  if (n->type == NODE_GVAR) {
    printf("la t0, %.*s\n",n->glen,n->gname); // load addr to temp reg
    printf("%s a0, 0(t0)\n",load_ins(n->ty)); // load word to reg
    return;
  }

    if (n->type == NODE_ADDR) {                       // compute WHERE it lives
    struct node_t* c = n->left;
    if (c->type == NODE_VAR)        printf("addi a0, s0, %d\n", c->offset);
    else if (c->type == NODE_GVAR)  printf("la a0, %.*s\n", c->glen, c->gname);
    else                            emit_expr(c->left);   // &*q is just q
    return;
  }

  if (n->type == NODE_DEREF) {                      // load FROM an address
    emit_expr(n->left);                             
    printf("%s a0, 0(a0)\n",load_ins(n->ty));
    return;
  }

  if (n->type == NODE_AND) {
    int id = label_count++;
    emit_expr(n->left);
    printf("beqz a0, and_end_%d\n",id);
    emit_expr(n->right);
    printf("and_end_%d:\n",id);
    printf("snez a0,a0\n");
    return;
  }


  if (n->type == NODE_OR) {
    int id = label_count++;
    emit_expr(n->left);
    printf("bnez a0, or_end_%d\n",id);
    emit_expr(n->right);
    printf("or_end_%d:\n",id);
    printf("snez a0,a0\n");
    return;
  }


  if (n->type == NODE_NOT) {
     emit_expr(n->left);
     printf("seqz a0, a0\n");
     return;
  }

  if (n->type == NODE_BNOT) {
    emit_expr(n->left);
    printf("not a0, a0\n");
    emit_trunc(n->ty);
    return;
  }


  if (n->type == NODE_CAST) {
    emit_expr(n->left);
    emit_trunc(n->ty);
    return;
  }

  if (n->type == NODE_CALL) {
    
    for (struct node_t* a = n->args; a != NULL; a = a->next) {
      emit_expr(a);
      emit_push();
    }

    for (int i = n->nargs - 1; i >= 0; i--) {
      printf("lw a%d, 0(sp)\n",i);
      printf("addi sp, sp, 4\n");
    }

    printf("jal ra, %.*s\n",n->clen,n->cname);
    return;
  }
  
  if (n->type == NODE_VAR) {
    printf("%s a0, %d(s0)\n",load_ins(n->ty),n->offset);
    return;
  }
  emit_bin(n);
  
  const char* instr;
  int u = is_unsigned(n->left->ty) || is_unsigned(n->right->ty);
  
  switch (n->type) {
    case NODE_ADD:
      instr = "add";
      break;
    case NODE_SUB:
      instr = "sub";
      break;
    case NODE_MUL:
      instr = "mul";
      break;
    case NODE_DIV:
      instr = u ? "divu" : "div";
      break;
    case NODE_MOD:
      instr = u ? "remu" : "rem";
      break;
    case NODE_BOR: 
      instr = "or";
      break;
    case NODE_BXOR: 
      instr = "xor";
      break;
    case NODE_BAND: 
      instr = "and";
      break;
    case NODE_SLL: 
      instr = "sll";
      break;
    case NODE_SRA:
      instr = is_unsigned(n->left->ty) ? "srl" : "sra";
      break;
    case NODE_LT: {
      printf("%s a0, t1, a0\n", u ? "sltu" : "slt");
      return;
    }
    case NODE_GT: {
      printf("%s a0,a0, t1\n", u ? "sltu" : "slt");
      return;
    }
    case NODE_LE: {
      printf("%s a0, a0, t1\n", u ? "sltu" : "slt");
      printf("xori a0, a0, 1\n");
      return;
    }
    case NODE_GE: {
      printf("%s a0, t1, a0\n", u ? "sltu" : "slt");
      printf("xori a0, a0, 1\n");
      return;
    }
    case NODE_EQ: {
      printf("sub a0, t1, a0\n");
      printf("seqz a0, a0\n");
      return;
    }
    case NODE_NE: {
      printf("sub a0, t1, a0\n");
      printf("snez a0, a0\n");
      return;
    }
    default:
      fprintf(stderr,"nullc fatal error : wrong instr\n");
      exit(1);
  
  }
  
  printf("%s a0, t1, a0\n",instr);
  emit_trunc(n->ty);
  return;

}
static void emit_stmt_list(struct node_t* s);

static void emit_stmt(struct node_t* s) {
  if (s->type  == NODE_PRINT) {
    emit_expr(s->left);
    printf("li a7, %d\n", is_unsigned(s->left->ty) ? 36 : 1);
    printf("ecall\n");
    printf("li a0, 10\n");
    printf("li a7, 11\n"); // prints new line
    printf("ecall\n");
  }

  if (s->type == NODE_ASSIGN) {
    if (s->left->type == NODE_DEREF) {
      emit_expr(s->left->left);
      emit_push();
      emit_expr(s->right);
      emit_pop();
      printf("%s a0, 0(t1)\n",store_ins(s->left->ty));
      return;
    }
    emit_expr(s->right);                         
    if (s->left->type == NODE_GVAR) {
      printf("la t0, %.*s\n", s->left->glen, s->left->gname);
      printf("%s a0, 0(t0)\n",store_ins(s->left->ty));
    } else {
      printf("%s a0, %d(s0)\n", store_ins(s->left->ty),s->left->offset);
    }
  }

  if (s->type == NODE_CALL) {
    emit_expr(s);
  }



  if (s->type == NODE_BLOCK) {
    emit_stmt_list(s->left);
  }

  if (s->type == NODE_IF) {
    int id = label_count++;
    emit_expr(s->cond);
    printf("beqz a0, else_%d\n",id);
    emit_stmt(s->then);
    printf("j endif_%d\n",id);
    printf("else_%d:\n",id);
    if (s->els) {
      emit_stmt(s->els);
    }
    printf("endif_%d:\n",id);
  }

  if (s->type == NODE_RET) {
    emit_expr(s->left);
    printf("j ret_%.*s\n",cur_flen,cur_fname);
  }

  if (s->type == NODE_WHL) {
    
    int id = label_count++;
    printf("while_%d:\n",id);
    emit_expr(s->cond);
    printf("beqz a0, endwhile_%d\n",id);
    emit_stmt(s->stmts);
    printf("j while_%d\n",id);
    printf("endwhile_%d:\n",id);
  }

}

static void emit_stmt_list(struct node_t* s) {
  for ( ; s != NULL ; s = s->next) emit_stmt(s);
}

static void emit_func(struct node_t* s) {
  cur_fname = s->fname;
  cur_flen  = s->flen;
  int frame = (8 + 4 * s->nlocal + 15) / 16 * 16; // kinda weird shit

  printf("%.*s:\n",s->flen, s->fname);


  printf("addi sp, sp, %d\n", -frame);
  printf("sw ra, %d(sp)\n", frame - 4);
  printf("sw s0, %d(sp)\n", frame - 8);
  printf("addi s0, sp, %d\n", frame);


  for (int i = 0; i < s->nparam ; i++) {
    printf("sw a%d, %d(s0)\n",i,-12 - 4 * i);
  }


  emit_stmt(s->funblock);

  printf("ret_%.*s:\n", s->flen, s->fname);
  printf("lw ra, -4(s0)\n");
  printf("lw t0, -8(s0)\n");
  printf("mv sp, s0\n");
  printf("mv s0, t0\n");
  printf("ret\n");

}

// main driver

char* read_file(const char* path) {
  FILE* f = fopen(path,"rb");
  if (!f) {
    perror(path);
    exit(1);
  }

  fseek(f,0,SEEK_END);
  int size = ftell(f);
  rewind(f);

  char* buf = malloc(size + 1);
  int n = fread(buf,1,size,f);
  buf[n] = '\0';
  fclose(f);

  return buf;


}


int main(int argc, char** argv) {

  if (argc != 2) {
    fprintf(stderr, "usage: nullc \"<expression>\"\n");
    return 1;
  }

  struct parser_t p;
  p.lx.src = read_file(argv[1]);
  p.lx.curr_pos = 0;
  p.nvars = 0;
  p.nglobals = 0;
  p.nfuncs = 0;
  p.cur_ret = ty_int;
  advance(&p);  // to load the first token

  struct node_t* tree = parse_program(&p); //ast
  if (p.curr.type != TOK_EOF) {
    fprintf(stderr, "parse error: expected end of input\n");
    exit(1);
  }
  //print_tree(tree);

  emit_init(&p);
  for (struct node_t* s = tree; s != NULL; s = s->next) {
    emit_func(s);
  }
  
  printf("\n");


  return 0;
}