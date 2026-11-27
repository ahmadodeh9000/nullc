// nullc: a small c compiler 
// @author: ahmad odeh 

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// defs
enum token_type_t{
  TOK_EOF, 
  TOK_NUMBER,

  TOK_PLUS,
  TOK_MINUS,
  TOK_STAR,
  TOK_SLASH,
  TOK_PERCENT,
  TOK_ASSIGN,

  TOK_INT,
  TOK_IDENT,

  TOK_LPAREN,
  TOK_RPAREN,
  TOK_LBRACE,
  TOK_RBRACE,
  TOK_SEMI,

  TOK_IF,
  TOK_ELSE,
  TOK_WHL,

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

  TOK_PRINT,
};

struct token_t {
  enum token_type_t type;
  int num_val;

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

static const struct keyword_t keywords[] = {
  {"print",TOK_PRINT},
  {"int",TOK_INT},
  {"if",TOK_IF},
  {"else",TOK_ELSE},
  {"while",TOK_WHL},
};

/// lexer & tokens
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
      tok.type = TOK_PLUS;
      lx->curr_pos++;
      return tok;
    }

    if (c == '-' ) {
      tok.type = TOK_MINUS;
      lx->curr_pos++;
      return tok;
    }

    if (c == '*') {
      tok.type = TOK_STAR;
      lx->curr_pos++;
      return tok;
    }

    if (c == '/') {
      tok.type = TOK_SLASH;
      lx->curr_pos++;
      return tok;
    }
    if (c == '%') {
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

    if (c == '=') {
      if (lx->src[lx->curr_pos + 1] == '=') {
        tok.type = TOK_EQ;
        lx->curr_pos+=2;
        return tok;
      }
      else {
        tok.type = TOK_ASSIGN;
        lx->curr_pos++;
        return tok;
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

    if (c == '&') {
      if (lx->src[lx->curr_pos + 1] == '&') {
        tok.type = TOK_AND;
        lx->curr_pos += 2;
        return tok;
      }

      // for now its an error

      else {
        fprintf(stderr, "bitwise and is not supported yet lol\n");
        exit(1);
      }
    }


   if (c == '|') {
      if (lx->src[lx->curr_pos + 1] == '|') {
        tok.type = TOK_OR;
        lx->curr_pos += 2;
        return tok;
      }

      // for now its an error

      else {
        fprintf(stderr, "bitwise or is not supported yet lol\n");
        exit(1);
      }
    }
    
    if (c == '<') {
      if (lx->src[lx->curr_pos + 1] == '=') {
        tok.type = TOK_LE;
        lx->curr_pos +=2;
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

      else {
        tok.type = TOK_GT;
        lx->curr_pos++;
        return tok;
      }
    }


    if (isnumber_(c)) {
      int val = 0;
      while (isnumber_(lx->src[lx->curr_pos])) {

        int c1 = lx->src[lx->curr_pos] - '0';
        val    = val * 10 + c1;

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
    
    fprintf(stderr, "lex error: unexpected '%c'\n", c);
    exit(1);

}


/// parser


struct var_t {
  const char* name; // var name
  int len;
  int offset; // -4, -8, bluh, bluh
};

struct parser_t {
  struct lexer_t lx;
  struct token_t curr;

  struct var_t vars[64];
  int nvars;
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

int declare_var(struct parser_t* p, const char* name, int len) {
  if (find_var(p,name,len) != NULL) {
    fprintf(stderr,"redeclared var name, use another name\n");
    exit(1);
  }

  if (p->nvars == 64) {
    fprintf(stderr,"too many variables\n");
    exit(1);
  }

  int offset = -4 * (p->nvars + 1);
  p->vars[p->nvars].name = name;
  p->vars[p->nvars].len = len;
  p->vars[p->nvars].offset = offset;

  p->nvars++;
  return offset;
}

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
  NODE_ASSIGN,
  NODE_IF,
  NODE_WHL,
  NODE_AND,
  NODE_OR,
  NODE_NOT,  
  NODE_BLOCK,
};

struct node_t {
  enum node_type_t type;
  struct node_t* next;
  union {
    int num_val;    // when type = node num
    int offset; // when type is var
    struct { struct node_t *left, *right; } ;
    struct { struct node_t *cond, *then, *els; }; // left is cond, r is stmt, and els is else
    struct { struct node_t *wcond, *stmts; }; // while
  };
};

// parse functions defs
static struct node_t* new_bin(struct node_t* l, struct node_t* r,enum node_type_t t);
static struct node_t* new_num(int val);
static struct node_t* new_var(int offset);
static struct node_t* new_if(struct node_t* cond, struct node_t* stmt, struct node_t* els);
static struct node_t* new_while(struct node_t* cond, struct node_t* stmts);

static void expect(struct parser_t* p,enum token_type_t t ,const char* msg);
static void advance(struct parser_t* p);

static struct node_t* parse_and(struct parser_t* p);
static struct node_t* parse_or(struct parser_t* p);

static struct node_t* parse_factor (struct parser_t* p) ;
static struct node_t* parse_term(struct parser_t* p);
static struct node_t* parse_add(struct parser_t* p) ;
static struct node_t* parse_relational(struct parser_t* p);
static struct node_t* parse_equality(struct parser_t* p);
static struct node_t* parse_expr(struct parser_t* p);
static struct node_t* parse_stmt(struct parser_t* p);
static struct node_t* parse_program(struct parser_t* p);
static struct node_t* parse_stmt_list(struct parser_t* p, int stop);

static struct node_t* new_bin(struct node_t* l, struct node_t* r,enum node_type_t t) {
  struct node_t* n = calloc(1, sizeof(struct node_t));
  n->type = t;
  n->left = l;
  n->right = r;
  

  return n;
}

static struct node_t* new_num(int val) {
  struct node_t* n = calloc(1,sizeof(struct node_t));
  n->type = NODE_NUM;
  n->num_val = val;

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
static struct node_t* new_while(struct node_t* cond, struct node_t* stmts) {
  struct node_t* n = calloc(1, sizeof(struct node_t));

  n->type = NODE_WHL;
  n->cond = cond;
  n->stmts = stmts;

  return n;

}


static struct node_t* new_var(int offset) {
  struct node_t* n = calloc(1, sizeof(struct node_t));
  n->offset = offset;
  n->type = NODE_VAR;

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


static struct node_t* parse_factor (struct parser_t* p) {
  if (p->curr.type == TOK_NUMBER) {
    struct node_t* n = new_num(p->curr.num_val);
    advance(p);
    return n;
  }

  if (p->curr.type == TOK_IDENT) {
    struct var_t* v = find_var(p,p->curr.name,p->curr.len);
    if (NULL == v) {
      fprintf(stderr, "parse error: undeclared variable '%.*s'\n", p->curr.len, p->curr.name);
      exit(1);
    }
    struct node_t* n = new_var(v->offset);
    advance(p);
    return n;
  }

  if (p->curr.type == TOK_MINUS) {
    advance(p);
    struct node_t* child = parse_factor(p);
    
    return new_bin(child, NULL, NODE_NEG);
  }

  if (p->curr.type == TOK_NOT) {
    advance(p);
    struct node_t* child = parse_factor(p);

    return new_bin(child, NULL, NODE_NOT);
  }

  if (p->curr.type == TOK_LPAREN) {
    advance(p);
    struct node_t* n = parse_expr(p);
    if (p->curr.type != TOK_RPAREN) {
      fprintf(stderr,"expected ')'\n");
      exit(1);
    }
    advance(p);
    return n;
  }

  fprintf(stderr,"expected '(' or a number\n");
  exit(1);

}


static struct node_t* parse_term(struct parser_t* p) {
  struct node_t* left = parse_factor(p);
  while (p->curr.type == TOK_STAR || p->curr.type == TOK_SLASH || p->curr.type == TOK_PERCENT) {
    enum token_type_t op = p->curr.type;
    advance(p);

    struct node_t* right = parse_factor(p);
    if (op == TOK_STAR)     left = new_bin(left,right,NODE_MUL);
    if (op == TOK_SLASH)    left = new_bin(left,right,NODE_DIV);
    if (op == TOK_PERCENT)  left = new_bin(left,right,NODE_MOD);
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
    if (op == TOK_PLUS)  left = new_bin(left,right,NODE_ADD);
    if (op == TOK_MINUS) left = new_bin(left,right,NODE_SUB);
    

  }


  return left;
}

static struct node_t* parse_equality(struct parser_t* p) {
  struct node_t* left = parse_relational(p);

  while (p->curr.type == TOK_EQ || p->curr.type == TOK_NE) {
    enum token_type_t op = p->curr.type;
    advance(p);
    struct node_t* right = parse_relational(p);
    if (op == TOK_EQ) left = new_bin(left,right,NODE_EQ);
    if (op == TOK_NE) left = new_bin(left,right,NODE_NE);
  }

  return left;
}

static struct node_t* parse_relational(struct parser_t* p) {
  struct node_t* left = parse_add(p);

  while (
    p->curr.type == TOK_GT ||
    p->curr.type == TOK_GE ||
    p->curr.type == TOK_LT ||
    p->curr.type == TOK_LE 
  ) 
  {
    enum token_type_t op = p->curr.type;
    advance(p);
    struct node_t* right = parse_add(p);
    if (op == TOK_GT) left = new_bin(left,right,NODE_GT);
    if (op == TOK_GE) left = new_bin(left,right,NODE_GE);
    if (op == TOK_LT) left = new_bin(left,right,NODE_LT);
    if (op == TOK_LE) left = new_bin(left,right,NODE_LE);
  }

  return left;
}

static struct node_t* parse_stmt_list(struct parser_t* p, int stop) {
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

  if (p->curr.type == TOK_WHL) {
    advance(p);
    expect(p,TOK_LPAREN,"expected '(' after while\n");
    struct node_t* cond = parse_expr(p);
    expect(p,TOK_RPAREN,"expected ')' after while\n");
    struct node_t* stmt = parse_stmt(p);

    return new_while(cond,stmt);
  }

  if (p->curr.type == TOK_INT) {
    advance(p);
    if (p->curr.type != TOK_IDENT) {
      fprintf(stderr,"expected variable name\n");
      exit(1);
    }

    const char* name = p->curr.name;
    int len = p->curr.len;
    advance(p);
    expect(p,TOK_ASSIGN, "expected '='");
    struct node_t* value = parse_expr(p);
    int offset = declare_var(p,name,len);
    expect(p,TOK_SEMI, "expected ';'");

    return new_bin(new_var(offset),value,NODE_ASSIGN);

  }

  if (p->curr.type == TOK_IDENT) {
    struct var_t* v = find_var(p,p->curr.name, p->curr.len);
    if (v == NULL) {
      fprintf(stderr, "parse error: undeclared variable '%.*s'\n", p->curr.len, p->curr.name);
      exit(1);
    }
    advance(p);
    expect(p,TOK_ASSIGN,"expected '='");
    struct node_t* value = parse_expr(p);
    expect(p,TOK_SEMI,"expected ';'");
    return new_bin(new_var(v->offset),value,NODE_ASSIGN);
  }

  fprintf(stderr, "parse error: expected a statement\n");
  exit(1);

}


static struct node_t* parse_and(struct parser_t* p) {
  struct node_t* left = parse_equality(p);

  while (p->curr.type == TOK_AND) {
    advance(p);
    struct node_t* right = parse_equality(p);
    left = new_bin(left, right, NODE_AND);
  }

  return left;
}

static struct node_t* parse_or (struct parser_t* p) {
  struct node_t* left = parse_and(p);

  while (p->curr.type == TOK_OR) {
    advance(p);
    struct node_t* right = parse_and(p);
    left = new_bin(left , right , NODE_OR);
  }

  return left;
}


static struct node_t* parse_expr(struct parser_t* p) {
  return parse_or(p);
}

static struct node_t* parse_program(struct parser_t* p) {
  return parse_stmt_list(p,TOK_EOF);
}

// emitter
//
static int label_count = 0;


static void emit_init(int nvars) {
  printf("# nullc rv32 code\n");
  printf(".text\n");
  printf("main:\n");
  printf("mv s0, sp\n");
  printf("addi sp, sp, %d\n",-4 * nvars);
}

static void emit_exit() {
  printf("li a7, 10\n"); // ecall 10 exit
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
    printf("li a0,%d\n",n->num_val);
    return;
  }

  if (n->type == NODE_NEG) {
    emit_expr(n->left);
    printf("sub a0, zero, a0\n");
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
  
  if (n->type == NODE_VAR) {
    printf("lw a0, %d(s0)\n",n->offset);
    return;
  }
  emit_bin(n);
  
  const char* instr;
  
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
      instr = "div";
      break;
    case NODE_MOD:
      instr = "rem";
      break;
    case NODE_LT: {
      printf("slt a0, t1, a0\n");
      return;
    }
    case NODE_GT: {
      printf("slt a0,a0, t1\n");
      return;
    }
    case NODE_LE: {
      printf("slt a0, a0, t1\n");
      printf("xori a0, a0, 1\n");
      return;
    }
    case NODE_GE: {
      printf("slt a0, t1, a0\n");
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
  return;

}
static void emit_stmt_list(struct node_t* s);

static void emit_stmt(struct node_t* s) {
  if (s->type  == NODE_PRINT) {
    emit_expr(s->left);
    printf("li a7, 1\n");
    printf("ecall\n");
    printf("li a0, 10\n");
    printf("li a7, 11\n"); // prints new line
    printf("ecall\n");
  }

  if (s->type == NODE_ASSIGN) {
    emit_expr(s->right);
    printf("sw a0, %d(s0)\n",s->left->offset);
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
  advance(&p);  // to load the first token

  struct node_t* tree = parse_program(&p); //ast
  if (p.curr.type != TOK_EOF) {
    fprintf(stderr, "parse error: expected end of input\n");
    exit(1);
  }
  //print_tree(tree);

  emit_init(p.nvars);
  for (struct node_t* s = tree; s != NULL; s = s->next) {
    emit_stmt(s);
  }
  emit_exit();
  printf("\n");

  return 0;
}

