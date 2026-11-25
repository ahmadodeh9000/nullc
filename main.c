// nullc: a small c compiler 
// @author: ahmad odeh 

#include <stdio.h>
#include <stdlib.h>


// defs
enum token_type_t{
  TOK_EOF, 
  TOK_NUMBER,

  TOK_PLUS,
  TOK_MINUS,
  TOK_STAR,
  TOK_SLASH,
  TOK_PERCENT,

  TOK_LPAREN,
  TOK_RPAREN,
};

struct token_t {
  enum token_type_t type;
  int num_val;
};

struct lexer_t {
  const char* src;
  int curr_pos;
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
static int isnumber_(int ch) {
  return ch >= '0' && ch <= '9';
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

    if (isspace_(c)) {
      lx->curr_pos++;
      return next_token(lx);
    }
    
    fprintf(stderr, "lex error: unexpected '%c'\n", c);
    exit(1);

}


/// parser

struct parser_t {
  struct lexer_t lx;
  struct token_t curr;
};

enum node_type_t {
  NODE_NUM,
  NODE_ADD,
  NODE_SUB,
  NODE_MUL,
  NODE_DIV,
  NODE_NEG,
  NODE_MOD,
};

struct node_t {
  enum node_type_t type;
  union {
    int num_val;    // when type = node num
    struct { struct node_t *left, *right; } ; // when type = node add
  };
};

// parse functions defs
static struct node_t* new_bin(struct node_t* l, struct node_t* r,enum node_type_t t);
static struct node_t* new_num(int val);

//static void print_tree(struct node_t* n);
void advance(struct parser_t* p);
static struct node_t* parse_factor (struct parser_t* p) ;
static struct node_t* parse_term(struct parser_t* p);
static struct node_t* parse_expr(struct parser_t* p) ;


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

/*
static void print_tree(struct node_t* n) {
  if (n->type == NODE_NUM) {
    printf("%d", n->num_val);
  } 
  if (n->type == NODE_ADD) {
    printf("(");
    print_tree(n->left);
    printf(" + ");
    print_tree(n->right);
    printf(")");
  }

  if (n->type == NODE_SUB){
    printf("(");
    print_tree(n->left);
    printf(" - ");
    print_tree(n->right);
    printf(")");
  }

  if (n->type == NODE_MUL){
    printf("(");
    print_tree(n->left);
    printf(" * ");
    print_tree(n->right);
    printf(")");
  }

  if (n->type == NODE_DIV){
    printf("(");
    print_tree(n->left);
    printf(" / ");
    print_tree(n->right);
    printf(")");
  }
  
}
*/

void advance(struct parser_t* p) {
  p->curr = next_token(&(p->lx));

}


static struct node_t* parse_factor (struct parser_t* p) {
  if (p->curr.type == TOK_NUMBER) {
    struct node_t* n = new_num(p->curr.num_val);
    advance(p);
    return n;
  }

  if (p->curr.type == TOK_MINUS) {
    advance(p);
    struct node_t* child = parse_factor(p);
    
    return new_bin(child, NULL, NODE_NEG);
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

static struct node_t* parse_expr(struct parser_t* p) {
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

// emitter

static void emit_init() {
  printf("# nullc rv32 code\n");
  printf(".text\n");
  printf("main:\n");
}

static void emit_exit() {
  printf("li a7, 1\n"); // ecall 1 print int
  printf("ecall\n");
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
    default:
      fprintf(stderr,"nullc fatal error : wrong instr\n");
      exit(1);
  
  }
  
  printf("%s a0, t1, a0\n",instr);

}



// main driver
int main(int argc, char** argv) {

  if (argc != 2) {
    fprintf(stderr, "usage: nullc \"<expression>\"\n");
    return 1;
  }

  struct parser_t p;
  p.lx.src = argv[1];
  p.lx.curr_pos = 0;
  advance(&p);  // to load the first token

  struct node_t* tree = parse_expr(&p); //ast
  if (p.curr.type != TOK_EOF) {
    fprintf(stderr, "parse error: expected end of input\n");
    exit(1);
  }
  //print_tree(tree);

  emit_init();
  emit_expr(tree);
  emit_exit();
  printf("\n");

  return 0;
}

