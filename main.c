// nullc: a small c-like compiler 
// @author: ahmad odeh 


/**
 * TODO: 1) maybe add defer keyword next week (done)
 *       2) and start writing nullc.nc so i can finally bootstrap ig
 *       3) after 10 hours with no sleep now we need to polish and start the fucking bootstrap but i need to make some cool shit first
 */

#if !defined(_WIN32) && !defined(__APPLE__) && !defined(_GNU_SOURCE)
#define _GNU_SOURCE   // strdup, realpath, popen... also under -std=c11 on Linux
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <stddef.h>
#include <sys/stat.h>
#ifdef _WIN32
// just the one Windows function we need, instead of all of windows.h (whose macros clash with ordinary names)
__declspec(dllimport) unsigned long __stdcall GetModuleFileNameA(void* module, char* buf, unsigned long size);
#define strdup _strdup
#include <process.h>
#include <direct.h>
#define getpid _getpid
#else
#include <unistd.h>
#include <sys/wait.h>
#include <dirent.h> 
#include <time.h> // i hate 4d hahahah
#endif

// =============================================================================================================//
// =============================================  LOGO =========================================================//
// =============================================================================================================//

static const char *const LOGO[] = {
"                                             @%%%%%%%%@                                             ",
"                                          @%%%%%%%%%%%%%%@                                          ",
"                                       @%%%%%%%%%%%%%%%%%%%%@                                       ",
"                                    @%%%%%%%%%%%%%%%%%%%%%%%%%%@@                                   ",
"                                @%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%@                                ",
"                             @%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%@                             ",
"                          @%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%@                          ",
"                       @%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%@                       ",
"                    @%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%@                    ",
"                @@%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%@                ",
"             @%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%@             ",
"          @%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%@          ",
"       @%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%@%#****#%@%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%@       ",
"    @%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%:                    :%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%@    ",
"  @%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%.                            .#%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%@  ",
" %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%#                                    #%%%%%%%%%%%%%%%%%%%%%%%%%%%%%@ ",
"@%%%%%%%%%%%%%%%%%%%%%%%%%%%%.                                        .%%%%%%%%%%%%%%%%%%%%%%%@@@@@@",
"%%%%%%%%%%%%%%%%%%%%%%%%%%@.                                            .@%%%%%%%%%%%%%%%%%@@@@@@@@@",
"%%%%%%%%%%%%%%%%%%%%%%%%%.                                                .%%%%%%%%%%%%%@@@@@@@@@@@@",
"%%%%%%%%%%%%%%%%%%%%%%%@                                                    @%%%%%%%%@@@@@@@@@@@@@@@",
"%%%%%%%%%%%%%%%%%%%%%%=                                                      -%%%%@@@@@@@@@@@@@@@@@@",
"%%%%%%%%%%%%%%%%%%%%%.                        :=%@@%+:                        =@@@@@@@@@@@@@@@@@@@@@",
"%%%%%%%%%%%%%%%%%%%%.                     %%%%%%%%%%%%%%%%                 %@@@@@@@@@@@@@@@@@@@@@@@@",
"%%%%%%%%%%%%%%%%%%%-                   %%%%%%%%%%%%%%%%%%%%%%           %@@@@@@@@@@@@@@@@@@@@@@@@@@@",
"%%%%%%%%%%%%%%%%%%@                  #%%%%%%#***********%%%%%%#     .@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@",
"%%%%%%%%%%%%%%%%%%                  %%%%%%%%%%%------%%%%%%%%%%% :@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@",
"%%%%%%%%%%%%%%%%%#                 %%%%%%%%%%%@@----#@%%%%%%%%@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@",
"%%%%%%%%%%%%%%%%%.                %%%%%%%=----*@----@+-----%@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@",
"%%%%%%%%%%%%%%%%%                .%%%%%----+%%%%----+%%%#----%@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@",
"%%%%%%%%%%%%%%%%%                @%%%%-----%%%%%----+@@@@-----@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@",
"%%%%%%%%%%%%%%%%@                @%%%%-----%%%%%----+@@@@=----#@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@",
"%%%%%%%%%%%%%%%%@                @%%%%-----@%%@@----+@@@@-----@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@",
"%%%%%%%%%%%%%%%%%                .%%%%%-----@@@@----+@@@#----@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@",
"%%%%%%%%%%%%%%%%%.                @%%%%%@+-----*----#-----+@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@",
"%%%%%%%%%%%%%%%%%#                 %%@@@@@@@@@@%----+@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@",
"%%%%%%%%%%%%%%%%%%                  @@@@@@@@@@@------@@@@@@@@@@@ :@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@",
"%%%%%%%%%%%%%%%%%%@                  #@@@@@@#***********@@@@@@%     .@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@",
"%%%%%%%%%%%%%%%%%%%-                   %@@@@@@@@@@@@@@@@@@@@%           %@@@@@@@@@@@@@@@@@@@@@@@@@@@",
"%%%%%%%%%%%%%%%%%%%%.                     @@@@@@@@@@@@@@@@                 %@@@@@@@@@@@@@@@@@@@@@@@@",
"%%%%%%%%%%%%%%%%%%%%%.                        :+%@@%+:.                       +@@@@@@@@@@@@@@@@@@@@@",
"%%%%%%%%%%%%%%%%%%@@@@=                                                      -@@@@@@@@@@@@@@@@@@@@@@",
"%%%%%%%%%%%%%%@@@@@@@@@@                                                    @@@@@@@@@@@@@@@@@@@@@@@@",
"%%%%%%%%%%%@@@@@@@@@@@@@@.                                                .@@@@@@@@@@@@@@@@@@@@@@@@@",
"%%%%%%%%@@@@@@@@@@@@@@@@@@@.                                            .@@@@@@@@@@@@@@@@@@@@@@@@@@@",
"@%%%%@@@@@@@@@@@@@@@@@@@@@@@@.                                        .@@@@@@@@@@@@@@@@@@@@@@@@@@@@@",
" %@@@@@@@@@@@@@@@@@@@@@@@@@@@@@*                                    #@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@ ",
"  @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@%.                            .%@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@  ",
"    @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@%:                    :%@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@    ",
"       @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@%**++**%@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@       ",
"          @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@          ",
"             @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@             ",
"                @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@                ",
"                    @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@                    ",
"                       @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@                       ",
"                          @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@                          ",
"                             @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@                             ",
"                                @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@                                ",
"                                    @@@@@@@@@@@@@@@@@@@@@@@@@@@@                                    ",
"                                       @@@@@@@@@@@@@@@@@@@@@@                                       ",
"                                          @@@@@@@@@@@@@@@@                                          ",
"                                             @@@@@@@@@@                                             ",
};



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
  TOK_SHL_ASSIGN,     // <<=
  TOK_SHR_ASSIGN,     // >>=
  TOK_BXOR_ASSIGN,    // ^=   (keep it last: the parser checks PLUS_ASSIGN..BXOR_ASSIGN)
  TOK_INC,
  TOK_DEC,

  TOK_INT,

  TOK_I8, TOK_I16, TOK_I32,
  TOK_U8, TOK_U16, TOK_U32,
  TOK_BOOL, TOK_CHAR,

  TOK_TRUE,
  TOK_FALSE,
  TOK_NULL,

  TOK_CONST,
  TOK_DEFER,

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
  TOK_QQ,   // ??

  TOK_BAND, // bitwise and
  TOK_BOR,  // bitwise or
  TOK_BNOT, // bitwise not
  TOK_BXOR, // bitwise xor
  TOK_BLSHIFT, // sll
  TOK_BRSHIFT, // sra (we need the sign), i miss my compiler when it was emitting shitty unoptimized riscv :(

  TOK_PRINT,

  TOK_STRING,
  TOK_LBRACKET,
  TOK_RBRACKET,
  TOK_DOT,
  TOK_ARROW,
  TOK_ELLIPSIS,

  TOK_I64, TOK_U64,
  TOK_F32, TOK_F64,
  TOK_FLOAT,
  TOK_VOID,
  TOK_FOR,
  TOK_BREAK,
  TOK_CONTINUE,
  TOK_STRUCT,
  TOK_ENUM,
  TOK_SIZEOF,
  TOK_EXTERN,
  TOK_IMPORT,
};

struct token_t {
  enum token_type_t type;
  long long num_val; 
  double fval;
  int big;   // a literal above 2^63-1: its bits are in num_val, and it only fits u64

  const char* name;
  int len;
  int line;
  int pos;   // where the token starts in the source
  int end;   // and where it ends
};

struct lexer_t {
  const char* src;
  int curr_pos;
  int line;
};

//==== errors =========================================================================
// every error points at a span of the source: file:line:col, the line itself, and ^^^ under the span.

static int err_line = 1;            // kept for imports; the real position is err_pos
static const char* err_file = "?";
static int opt_debug = 0;            // -debug: check pointers for null while the program runs
static const char* fw_dirs[16];      // -FDIR: extra folders with macOS frameworks (for import and linking)
static int nfw_dirs = 0;
static char cli_cflags[8192];   // -I and -D from the command line, for clang when it reads C headers

// what clang gets when it reads C headers: NULLC_CFLAGS, then -I / -D from the command line
static const char* c_flags(void) {
  static char b[16384];
  const char* env = getenv("NULLC_CFLAGS");
  snprintf(b, sizeof b, "%s%s%s", env ? env : "", env && cli_cflags[0] ? " " : "", cli_cflags);
  return b[0] ? b : NULL;
}
static const char* err_src = "";    // source text of the file being compiled
static int err_pos = 0;             // byte offset where the current token starts
static int err_end = 0;             // and where it ends

#if defined(__GNUC__) || defined(__clang__)
#define NORETURN __attribute__((noreturn))
#else
#define NORETURN
#endif

static int use_color(void) {
#ifdef _WIN32
  return 0;   // classic Windows consoles don't understand color codes
#else
  return isatty(2);
#endif
}

NORETURN static void vreport(int pos, int end, const char* help, const char* fmt, va_list ap) {
  if (strncmp(fmt, "parse error: ", 13) == 0) fmt += 13;
  else if (strncmp(fmt, "lex error: ", 11) == 0) fmt += 11;

  int c = use_color();
  const char* red   = c ? "\033[1;31m" : "";
  const char* bold  = c ? "\033[1m" : "";
  const char* blue  = c ? "\033[1;34m" : "";
  const char* green = c ? "\033[1;32m" : "";
  const char* off   = c ? "\033[0m" : "";

  int srclen = (int)strlen(err_src);
  if (pos > srclen) pos = srclen;
  if (pos < 0) pos = 0;

  int line = 1, ls = 0;
  for (int i = 0; i < pos; i++) {
    if (err_src[i] == '\n') { line++; ls = i + 1; }
  }
  int le = ls;
  while (err_src[le] && err_src[le] != '\n') le++;
  while (le > ls && err_src[le - 1] == '\r') le--;   // Windows line endings
  int col = pos - ls + 1;

  fprintf(stderr, "%s%s:%d:%d:%s %serror:%s %s", bold, err_file, line, col, off, red, off, bold);
  vfprintf(stderr, fmt, ap);
  fprintf(stderr, "%s", off);
  size_t fl = strlen(fmt);
  if (fl == 0 || fmt[fl - 1] != '\n') fprintf(stderr, "\n");

  if (srclen > 0) {
    char num[16];
    int w = snprintf(num, sizeof num, "%d", line);
    fprintf(stderr, "%s%*s |%s\n", blue, w, "", off);
    fprintf(stderr, "%s%d |%s %.*s\n", blue, line, off, le - ls, err_src + ls);
    fprintf(stderr, "%s%*s |%s ", blue, w, "", off);
    for (int i = ls; i < pos; i++) fputc(err_src[i] == '\t' ? '\t' : ' ', stderr);
    int stop = end < le ? end : le;
    int n = stop - pos;
    if (n < 1) n = 1;
    fprintf(stderr, "%s", red);
    for (int i = 0; i < n; i++) fputc('^', stderr);
    fprintf(stderr, "%s\n", off);
    if (help) fprintf(stderr, "%s%*s = help:%s %s\n", green, w, "", off, help);
  } else if (help) {
    fprintf(stderr, "  help: %s\n", help);
  }
  exit(1);
}

// error at the current token
NORETURN static void report(const char* fmt, ...) {
  va_list ap;
  va_start(ap, fmt);
  vreport(err_pos, err_end, NULL, fmt, ap);
  va_end(ap);
}

// error at a span, with an optional help line
NORETURN static void report_at(int pos, int end, const char* help, const char* fmt, ...) {
  va_list ap;
  va_start(ap, fmt);
  vreport(pos, end, help, fmt, ap);
  va_end(ap);
}

// error at the current token, with a help line
NORETURN static void report_help(const char* help, const char* fmt, ...) {
  va_list ap;
  va_start(ap, fmt);
  vreport(err_pos, err_end, help, fmt, ap);
  va_end(ap);
}

// how many single-letter edits (insert, delete, change, swap two neighbours) turn a into b
static int edit_distance(const char* a, int al, const char* b, int bl) {
  int pp[64], prev[64], cur[64];
  if (al > 62 || bl > 62) return 99;
  for (int j = 0; j <= bl; j++) prev[j] = j;
  for (int i = 1; i <= al; i++) {
    cur[0] = i;
    for (int j = 1; j <= bl; j++) {
      int cost = a[i - 1] == b[j - 1] ? 0 : 1;
      int best = prev[j] + 1;
      if (cur[j - 1] + 1 < best) best = cur[j - 1] + 1;
      if (prev[j - 1] + cost < best) best = prev[j - 1] + cost;
      if (i > 1 && j > 1 && a[i - 1] == b[j - 2] && a[i - 2] == b[j - 1] && pp[j - 2] + 1 < best) best = pp[j - 2] + 1;
      cur[j] = best;
    }
    for (int j = 0; j <= bl; j++) { pp[j] = prev[j]; prev[j] = cur[j]; }
  }
  return prev[bl];
}

// "did you mean" search: feed candidates one by one, keep the closest
struct suggest_t {
  const char* want;
  int wlen;
  const char* best;
  int blen;
  int dist;
};

static void suggest_start(struct suggest_t* s, const char* want, int wlen) {
  s->want = want;
  s->wlen = wlen;
  s->best = NULL;
  s->blen = 0;
  s->dist = 99;
}

static void suggest_try(struct suggest_t* s, const char* name, int len) {
  if (len == 0) return;
  int d = edit_distance(s->want, s->wlen, name, len);
  int limit = s->wlen <= 3 ? 1 : s->wlen <= 6 ? 2 : 3;
  if (d <= 0 || d > limit) return;
  int better = d < s->dist                                   // closer
            || (d == s->dist && len < s->blen)               // tie: shorter wins
            || (d == s->dist && len == s->blen && memcmp(name, s->best, len) < 0);   // still tied: alphabetical
  if (better) {
    s->best = name;
    s->blen = len;
    s->dist = d;
  }
}

static char* suggest_text(struct suggest_t* s) {
  if (!s->best) return NULL;
  char* b = malloc(s->blen + 32);
  snprintf(b, s->blen + 32, "did you mean '%.*s'?", s->blen, s->best);
  return b;
}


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
  {"true",TOK_TRUE},
  {"false",TOK_FALSE},
  {"null",TOK_NULL},
  {"if",TOK_IF},
  {"else",TOK_ELSE},
  {"while",TOK_WHL},
  {"const", TOK_CONST},
  {"return",TOK_RET},
  {"i64",TOK_I64},
  {"u64",TOK_U64},
  {"f32",TOK_F32},
  {"f64",TOK_F64},
  {"void",TOK_VOID},
  {"for",TOK_FOR},
  {"break",TOK_BREAK},
  {"defer",TOK_DEFER},
  {"continue",TOK_CONTINUE},
  {"struct",TOK_STRUCT},
  {"enum",TOK_ENUM},
  {"sizeof",TOK_SIZEOF},
  {"extern",TOK_EXTERN},
  {"import",TOK_IMPORT},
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
  tok.pos = start;
  tok.line = lx->line;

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


static int lex_escape(struct lexer_t* lx) {
  char e = lx->src[lx->curr_pos];
  if (e == 'n')  return 10;
  if (e == 't')  return 9;
  if (e == 'r')  return 13;
  if (e == '0')  return 0;
  if (e == '\\') return 92;
  if (e == '\'') return 39;
  if (e == '"')  return 34;
  report("lex error: unknown escape '\\%c'\n", e);
}

static struct token_t next_token(struct lexer_t* lx) {
    for (;;) {   // spaces and comments: a loop, not one recursive call per character (3M spaces blew the stack)
      char k = lx->src[lx->curr_pos];
      if (isspace_(k)) { if (k == '\n') lx->line++; lx->curr_pos++; continue; }
      if (k == '#' || (k == '/' && lx->src[lx->curr_pos + 1] == '/')) {
        while (lx->src[lx->curr_pos] != '\n' && lx->src[lx->curr_pos] != '\0') lx->curr_pos++;
        continue;
      }
      break;
    }
    struct token_t tok = {0}; 
    char c = lx->src[lx->curr_pos];
    err_line = lx->line;
    tok.line = lx->line;
    tok.pos = lx->curr_pos;
    err_pos = lx->curr_pos;
    err_end = lx->curr_pos + 1;
    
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

      if (lx->src[lx->curr_pos + 1] == '>') {
        lx->curr_pos += 2;
        tok.type = TOK_ARROW;
        return tok;
      }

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

    if (c == '[') {
      tok.type = TOK_LBRACKET;
      lx->curr_pos++;
      return tok;
    }

    if (c == ']') {
      tok.type = TOK_RBRACKET;
      lx->curr_pos++;
      return tok;
    }

    if (c == '.') {
      if (lx->src[lx->curr_pos + 1] == '.' && lx->src[lx->curr_pos + 2] == '.') {
        lx->curr_pos += 3;
        tok.type = TOK_ELLIPSIS;
        return tok;
      }
      tok.type = TOK_DOT;
      lx->curr_pos++;
      return tok;
    }

    if (c == '"') {
      lx->curr_pos++;
      int cap = 16, n = 0;
      char* buf = malloc(cap);
      for (;;) {
        char ch = lx->src[lx->curr_pos];
        if (ch == '\0' || ch == '\n') { report("lex error: unterminated string\n"); }
        if (ch == '"') { lx->curr_pos++; break; }
        int v;
        if (ch == '\\') { lx->curr_pos++; v = lex_escape(lx); }
        else v = (unsigned char)ch;
        lx->curr_pos++;
        if (n + 1 >= cap) { cap *= 2; buf = realloc(buf, cap); }
        buf[n++] = (char)v;
      }
      buf[n] = '\0';
      tok.type = TOK_STRING;
      tok.name = buf;
      tok.len = n;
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

    if (c == '?') {
      if (lx->src[lx->curr_pos + 1] != '?') report_help("nullC has no '?:', use an if; '?\?' handles null pointers", "unexpected '?'");
      tok.type = TOK_QQ;
      lx->curr_pos += 2;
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
        report_help("nullC assigns with ':=' and compares with '=='", "unexpected '=': use ':=' to assign or '==' to compare");
      }
    }

    if (c == ':') {
      if (lx->src[lx->curr_pos +  1] == '=') {
        tok.type = TOK_ASSIGN;
        lx->curr_pos += 2;
        return tok;
      }

      else {
        report("expected ':='\n");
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
      
      if (ch == '\0' || ch == '\n') {report("lex error : unterminated char literal\n");}

      if (ch == '\\') {                       
        lx->curr_pos++;
        v = lex_escape(lx);
      } else {
        v = (unsigned char)ch;
      }

      lx->curr_pos ++;
      if (lx->src[lx->curr_pos] != '\'') { report("lex error: expected closing '\n"); }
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
        if (lx->src[lx->curr_pos + 2] == '=') { tok.type = TOK_SHL_ASSIGN; lx->curr_pos += 3; return tok; }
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
        if (lx->src[lx->curr_pos + 2] == '=') { tok.type = TOK_SHR_ASSIGN; lx->curr_pos += 3; return tok; }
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
        unsigned long long res = 0;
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

          if (res > (0xFFFFFFFFFFFFFFFFULL - val) / 16) { report("lex error: number too large (more than 64 bits)\n"); }
          res = (res * 16) + val;
          lx->curr_pos++;
          digits++;

        }
        
        if (!digits) {
          report("lex error: expected hex digits after 0x\n");
        }


        tok.num_val = (long long)res;
        tok.big = res > 0x7FFFFFFFFFFFFFFFULL;
        tok.type = TOK_NUMBER;
        return tok;
        
      }

      // for binary numbers (unsigned or signed give the same value so revised it later)

      if (c == '0' && (lx->src[lx->curr_pos + 1] == 'b' || lx->src[lx->curr_pos + 1] == 'B')) {
        unsigned long long res = 0;
        int digits = 0;
        lx->curr_pos += 2;


        for (;;) {
          char cc = lx->src[lx->curr_pos];

          if (cc == '0' || cc == '1') {
            if (res > (0xFFFFFFFFFFFFFFFFULL >> 1)) { report("lex error: number too large (more than 64 bits)\n"); }
            res = (res << 1) | (cc - '0');
            digits++;
            lx->curr_pos ++;
          }

          else {
            break;
          }
          

        }

        if (!digits) {report("lex error: could not read binary number\n");}
        

        tok.num_val = (long long)res;
        tok.big = res > 0x7FFFFFFFFFFFFFFFULL;
        tok.type = TOK_NUMBER;

        return tok;


      }

      int start = lx->curr_pos;
      int p = start;
      while (isnumber_(lx->src[p])) p++;
      int is_float = 0;
      if (lx->src[p] == '.' && isnumber_(lx->src[p + 1])) {
        is_float = 1;
        p++;
        while (isnumber_(lx->src[p])) p++;
      }
      if (lx->src[p] == 'e' || lx->src[p] == 'E') {
        int q = p + 1;
        if (lx->src[q] == '+' || lx->src[q] == '-') q++;
        if (isnumber_(lx->src[q])) {
          is_float = 1;
          p = q;
          while (isnumber_(lx->src[p])) p++;
        }
      }
      if (is_float) {
        tok.type = TOK_FLOAT;
        tok.fval = strtod(lx->src + start, NULL);
        lx->curr_pos = p;
        return tok;
      }

      unsigned long long val = 0; 
      while (isnumber_(lx->src[lx->curr_pos])) {

        int c1 = lx->src[lx->curr_pos] - '0';
        if (val > (0xFFFFFFFFFFFFFFFFULL - c1) / 10) { report("lex error: number too large (more than 64 bits)\n"); }
        val    = val * 10 + c1;

        lx->curr_pos++;
      }
   
      tok.type = TOK_NUMBER;
      tok.num_val = (long long)val;
      tok.big = val > 0x7FFFFFFFFFFFFFFFULL;
      return tok;
    }

    if (my_isalpha(c)) {
      return lex_word(lx);
    }

    if (isspace_(c)) {
      if (c == '\n') lx->line++;
      lx->curr_pos++;
      return next_token(lx);
    }

    if (c == '#') {
      while (lx->src[lx->curr_pos] != '\n' && lx->src[lx->curr_pos] != '\0') {
        lx->curr_pos++;
      }
      return next_token(lx);
    }
    
    report("lex error: unexpected '%c'\n", c);

}

// a token plus where it ends
static struct token_t lex_token(struct lexer_t* lx) {
  struct token_t t = next_token(lx);
  if ((t.type == TOK_NUMBER || t.type == TOK_FLOAT) && (my_isalpha(lx->src[lx->curr_pos]) || isnumber_(lx->src[lx->curr_pos]))) {
    int e = lx->curr_pos;
    while (my_isalpha(lx->src[e]) || isnumber_(lx->src[e])) e++;
    report_at(t.pos, e, "a name can't start with a digit, and a number can't have letters in it", "'%.*s' is not a number", e - t.pos, lx->src + t.pos);
  }
  t.end = lx->curr_pos;
  if (t.end <= t.pos) t.end = t.pos + 1;
  err_pos = t.pos;
  err_end = t.end;
  return t;
}

//==============================================================================================================//
//===============================================     PARSER     ===============================================//
//==============================================================================================================//

//==== types==============================================================================
enum type_kind_t {
  TY_INT,
  TY_PTR,
  TY_VOID,
  TY_ARRAY,
  TY_STRUCT,
  TY_FLOAT,
  TY_FUNC,     // what a 'fn' points at: fn i32(i32) is a pointer to one of these
};

struct field_t {
  const char* name;
  int len;
  struct type_t* ty;
  int offset;      // bytes; for a bitfield, the byte its bits start in
  int bit, width;  // a C bitfield: its first bit within that byte, and how many bits (0 = not a bitfield)
};

struct type_t {
  enum type_kind_t kind;
  int size;
  int is_signed;
  struct type_t* base;   // pointer target or array element
  int align;
  int arr_len;           // arrays
  const char* name;      // structs
  int name_len;
  struct field_t* fields;
  int nfields;
  int complete;
  int nonnull;           // T!: a pointer that is never null
  const char* cspell;    // a C struct's name as C writes it ("struct stat", "Color"), for generated C
  struct type_t** params; // TY_FUNC: parameter types (base is the return type)
  int nparams;
  int variadic;
};


static struct type_t ty_i8_   = { .kind = TY_INT, .size = 1, .is_signed = 1, .align = 1, .complete = 1 };
static struct type_t ty_i16_  = { .kind = TY_INT, .size = 2, .is_signed = 1, .align = 2, .complete = 1 };
static struct type_t ty_i32_  = { .kind = TY_INT, .size = 4, .is_signed = 1, .align = 4, .complete = 1 };
static struct type_t ty_i64_  = { .kind = TY_INT, .size = 8, .is_signed = 1, .align = 8, .complete = 1 };
static struct type_t ty_u8_   = { .kind = TY_INT, .size = 1, .is_signed = 0, .align = 1, .complete = 1 };
static struct type_t ty_u16_  = { .kind = TY_INT, .size = 2, .is_signed = 0, .align = 2, .complete = 1 };
static struct type_t ty_u32_  = { .kind = TY_INT, .size = 4, .is_signed = 0, .align = 4, .complete = 1 };
static struct type_t ty_u64_  = { .kind = TY_INT, .size = 8, .is_signed = 0, .align = 8, .complete = 1 };
static struct type_t ty_bool_ = { .kind = TY_INT, .size = 1, .is_signed = 0, .align = 1, .complete = 1 }; // same as u8
static struct type_t ty_void_ = { .kind = TY_VOID, .size = 0, .align = 1, .complete = 1 };
static struct type_t ty_f32_  = { .kind = TY_FLOAT, .size = 4, .is_signed = 1, .align = 4, .complete = 1 };
static struct type_t ty_f64_  = { .kind = TY_FLOAT, .size = 8, .is_signed = 1, .align = 8, .complete = 1 };

static struct type_t* ty_i8   = &ty_i8_;
static struct type_t* ty_i16  = &ty_i16_;
static struct type_t* ty_i32  = &ty_i32_;
static struct type_t* ty_i64  = &ty_i64_;
static struct type_t* ty_u8   = &ty_u8_;
static struct type_t* ty_u16  = &ty_u16_;
static struct type_t* ty_u32  = &ty_u32_;
static struct type_t* ty_u64  = &ty_u64_;
static struct type_t* ty_bool = &ty_bool_;
static struct type_t* ty_void = &ty_void_;
static struct type_t* ty_int  = &ty_i32_;
static struct type_t* ty_f32  = &ty_f32_;
static struct type_t* ty_f64  = &ty_f64_;

static struct type_t* ptr_to (struct type_t* base) {
  struct type_t* t = calloc(1, sizeof(struct type_t));

  t->kind = TY_PTR;
  t->base = base;
  t->size = 8;
  t->align = 8;
  t->complete = 1;

  return t;
}

// the type behind 'fn RET(PARAMS)'
static struct type_t* func_type(struct type_t* ret, struct type_t** params, int n, int variadic) {
  struct type_t* t = calloc(1, sizeof(struct type_t));
  t->kind = TY_FUNC;
  t->base = ret;
  t->size = 1;
  t->align = 1;
  t->nparams = n;
  t->variadic = variadic;
  if (n) {
    t->params = calloc(n, sizeof(struct type_t*));
    for (int i = 0; i < n; i++) t->params[i] = params[i];
  }
  return t;
}

static int is_fnptr(struct type_t* t) {
  return t && t->kind == TY_PTR && t->base && t->base->kind == TY_FUNC;
}

static struct type_t* array_of(struct type_t* base, int n) {
  struct type_t* t = calloc(1, sizeof(struct type_t));

  t->kind = TY_ARRAY;
  t->base = base;
  t->arr_len = n;
  t->size = base->size * n;
  t->align = base->align;
  t->complete = 1;

  return t;
}

static int align_up(int n, int a) {
  return (n + a - 1) / a * a;
}

static int is_type_tok(int t) {
  return t == TOK_INT || t == TOK_I8 || t == TOK_I16 || t == TOK_I32 || t == TOK_I64 ||
  t == TOK_U8 || t == TOK_U16 || t == TOK_U32 || t == TOK_U64 || t == TOK_BOOL || t == TOK_CHAR || t == TOK_VOID ||
  t == TOK_F32 || t == TOK_F64;
}

//==== vars ===========================================================================
struct var_t {
  const char* name; // var name
  int len;
  int offset;       // unique id of a local (names its alloca)
  long long init;   // for global
  double finit;     // for a float global
  const char* init_str; // for global u8* := "..."
  const char* init_fn;  // for a global 'fn' := some_function
  int init_strlen;
  struct type_t* ty;
  int depth;        // block depth it was declared at
  int dead;         // its block has ended
  int is_extern;    // a global that lives in C (e.g. stdout)
  const char* sym;  // its real symbol name, when it differs (macOS: stdout is __stdoutp)
  struct node_t** ainit; // a global array's values, one per scalar, NULL = 0
};


struct func_t {
  const char* name;
  int len;
  struct type_t* ret;
  int nparams;
  struct type_t* params[32];
  int variadic;
  int is_extern;
  int wrap;             // C function nullC can't call directly (struct by value, static inline): call a generated C helper
  int sret;             // the helper returns the struct through a pointer (its first argument)
  const char* wrap_def; // the helper's C code
  int alias;            // '#define pcre2_compile pcre2_compile_8': index + 1 of the real function
  int getter;           // a C macro used like a variable: 1 = its value, 2 = its address (errno = 0 works)
  int defined;
  int used;
  int pos, end;     // where it was first declared
  const char* src;  // in which file
  const char* file;
};

struct named_type_t {
  const char* name;
  int len;
  struct type_t* ty;
};

struct const_t {
  const char* name;
  int len;
  long long val;
  int is_float;     // from a C #define like M_PI
  double fval;
  int is_bool; // for const bool
  struct type_t* cty; // a 64-bit C constant like ((uint64_t)-1): keeps its width in '...' calls
  int big;            // a u64 value above 2^63-1 (val holds its bits)
};

#define MAX_VARS 2048
#define MAX_GLOBALS 65536
#define MAX_FUNCS 65536
#define MAX_TYPES 65536
#define MAX_CONSTS 262144
#define MAX_IMPORTS 512

//====== parser main ===================================================================
struct parser_t {
  struct lexer_t lx;
  struct token_t curr;

  struct var_t vars[MAX_VARS];
  int nvars;
  int depth;
  int loop_depth;
  int in_defer;          // inside a defer: no return, and no break/continue out of it
  int defer_loop_base;   // loop_depth where the current defer started
  struct var_t globals[MAX_GLOBALS];
  int nglobals;
  struct func_t funcs[MAX_FUNCS];
  int nfuncs;
  struct type_t* cur_ret;
  struct named_type_t types[MAX_TYPES];
  int ntypes;
  struct const_t consts[MAX_CONSTS];
  int nconsts;
  const char* imports[MAX_IMPORTS];
  int nimports;
  const char* import_keys[MAX_IMPORTS];   // each import's real path: "./a.nc" and "a.nc" are one file
  const char* cur_path;

  struct node_t* prog_head;
  struct node_t* prog_tail;
  int prev_end;     // where the previous token ended (for "expected ';'")
};

static int name_eq(const char* a, int alen, const char* b, int blen) {
  return alen == blen && strncmp(a, b, alen) == 0;
}

struct var_t* find_var(struct parser_t* p, const char* name, int len) {
  for ( int i = p->nvars - 1; i >= 0; i--) {
    if (!p->vars[i].dead && name_eq(p->vars[i].name, p->vars[i].len, name, len)) {
      return &p->vars[i];
    }
  }

  return NULL;
}

//==== name index: a hash table over a table of named entries =========================
// C headers like SDL or macOS frameworks add tens of thousands of names, so looking them
// up one by one gets slow. Entries are only ever appended, so the index catches up lazily:
// before each lookup it adds the entries added since the last one. The first entry with
// a name wins, like the old front-to-back search.
struct name_index_t { int* slot; int cap; int count; int done; };

static unsigned name_hash(const char* s, int len) {
  unsigned h = 2166136261u;
  for (int i = 0; i < len; i++) h = (h ^ (unsigned char)s[i]) * 16777619u;
  return h;
}

#define ENTRY_NAME(base, stride, noff, i) (*(const char**)((base) + (size_t)(i) * (stride) + (noff)))
#define ENTRY_LEN(base, stride, loff, i)  (*(const int*)((base) + (size_t)(i) * (stride) + (loff)))

// returns the entry's index, or -1
static int name_index_find(struct name_index_t* ix, const char* base, size_t stride, size_t noff, size_t loff,
                           int n, const char* name, int len) {
  while (ix->done < n) {   // catch up with new entries
    if (2 * (ix->count + 1) > ix->cap) {   // grow and re-add everything
      int cap = ix->cap ? ix->cap * 2 : 1024;
      int* slot = calloc((size_t)cap, sizeof(int));
      for (int k = 0; k < ix->cap; k++) {
        int e = ix->slot[k];
        if (!e) continue;
        unsigned h = name_hash(ENTRY_NAME(base, stride, noff, e - 1), ENTRY_LEN(base, stride, loff, e - 1)) & (unsigned)(cap - 1);
        while (slot[h]) h = (h + 1) & (unsigned)(cap - 1);
        slot[h] = e;
      }
      free(ix->slot);
      ix->slot = slot;
      ix->cap = cap;
    }
    int i = ix->done++;
    const char* en = ENTRY_NAME(base, stride, noff, i);
    if (!en) continue;
    int el = ENTRY_LEN(base, stride, loff, i);
    unsigned h = name_hash(en, el) & (unsigned)(ix->cap - 1);
    int dup = 0;
    while (ix->slot[h]) {
      int e = ix->slot[h] - 1;
      if (name_eq(ENTRY_NAME(base, stride, noff, e), ENTRY_LEN(base, stride, loff, e), en, el)) { dup = 1; break; }
      h = (h + 1) & (unsigned)(ix->cap - 1);
    }
    if (!dup) { ix->slot[h] = i + 1; ix->count++; }
  }
  if (!ix->cap) return -1;
  unsigned h = name_hash(name, len) & (unsigned)(ix->cap - 1);
  while (ix->slot[h]) {
    int e = ix->slot[h] - 1;
    if (name_eq(ENTRY_NAME(base, stride, noff, e), ENTRY_LEN(base, stride, loff, e), name, len)) return e;
    h = (h + 1) & (unsigned)(ix->cap - 1);
  }
  return -1;
}

static struct name_index_t globals_ix, funcs_ix, types_ix, consts_ix;

struct var_t* find_global(struct parser_t* p, const char* name, int len) {
  int i = name_index_find(&globals_ix, (const char*)p->globals, sizeof(struct var_t), offsetof(struct var_t, name), offsetof(struct var_t, len), p->nglobals, name, len);
  return i < 0 ? NULL : &p->globals[i];
}

static struct func_t* find_func(struct parser_t* p, const char* name, int len) {
  int i = name_index_find(&funcs_ix, (const char*)p->funcs, sizeof(struct func_t), offsetof(struct func_t, name), offsetof(struct func_t, len), p->nfuncs, name, len);
  return i < 0 ? NULL : &p->funcs[i];
}

static struct type_t* find_named_type(struct parser_t* p, const char* name, int len) {
  int i = name_index_find(&types_ix, (const char*)p->types, sizeof(struct named_type_t), offsetof(struct named_type_t, name), offsetof(struct named_type_t, len), p->ntypes, name, len);
  return i < 0 ? NULL : p->types[i].ty;
}

static struct const_t* find_const(struct parser_t* p, const char* name, int len) {
  int i = name_index_find(&consts_ix, (const char*)p->consts, sizeof(struct const_t), offsetof(struct const_t, name), offsetof(struct const_t, len), p->nconsts, name, len);
  return i < 0 ? NULL : &p->consts[i];
}

int declare_var(struct parser_t* p, const char* name, int len, struct type_t* ty) {
  for (int i = 0; i < p->nvars; i++) {
    struct var_t* v = &p->vars[i];
    if (!v->dead && v->depth == p->depth && name_eq(v->name, v->len, name, len)) {
      report("redeclared var name '%.*s', use another name\n", len, name);
    }
  }

  if (p->nvars == MAX_VARS) {
    report("too many variables\n");
  }

  int offset = -4 * (p->nvars + 1) - 8; // fuck my life
  struct var_t* v = &p->vars[p->nvars];
  memset(v, 0, sizeof(*v));
  v->name = name;
  v->len = len;
  v->offset = offset;
  v->ty = ty;
  v->depth = p->depth;

  p->nvars++;
  return offset;
}

static void scope_exit(struct parser_t* p) {
  for (int i = 0; i < p->nvars; i++) {
    if (p->vars[i].depth == p->depth) p->vars[i].dead = 1;
  }
}

static struct var_t* declare_global(struct parser_t* p, const char* name, int len, struct type_t* ty) {
  if (find_global(p,name,len) != NULL || find_func(p, name, len) != NULL) {
    report("redeclared var name '%.*s', use another name\n", len, name);
  }

  if (p->nglobals == MAX_GLOBALS) {
    report("too many globals\n");
  }

  struct var_t* g = &p->globals[p->nglobals++];
  memset(g, 0, sizeof(*g));
  g->name = name;
  g->len = len;
  g->ty = ty;
  return g;
}

// easter egg: (for the readers who is seeing this, i know one file compiler is stupid but i am trying to write good comments until i polish, and thanks for ur support :D )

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
  NODE_FUNCREF,   // a function used as a value: @name
  NODE_CALLPTR,   // a call through a fn value
  NODE_RET,
  NODE_BLOCK,
  NODE_CAST,
  NODE_STR,
  NODE_MEMBER,
  NODE_FOR,
  NODE_BREAK,
  NODE_CONTINUE,
  NODE_DEFER,      // defer stmt : left = the statement to run when the block ends
  NODE_COALESCE,   // a ?? b : cond = a, then = fallback value, els = fallback statement
  NODE_FNUM,
  NODE_CACHED,     // x += 1, x++: reads x through the address ll_assign already worked out (left = x)
};

struct node_t {
  enum node_type_t type;
  struct node_t* next;
  struct type_t* ty;
  int pos, end;     // source span, for error messages
  int big;          // a literal above 2^63-1 (only fits u64)
  int fixed;        // for true , false and null
  const char* where; // "file.nc:12", for runtime error messages
  int sret_off;      // a call that returns a struct: the hidden local it lands in
  struct node_t* callee; // NODE_CALLPTR: the fn value being called
  int mbit, mwidth;      // NODE_MEMBER of a C bitfield
  int munaligned;        // NODE_MEMBER of a packed C struct: load and store it with align 1
  union {
    long long num_val;    // when type = node num
    double fnum;          // when type = node fnum
    int offset; // when type is var
    struct { struct node_t *left, *right; } ;
    struct { struct node_t *cond, *then, *els; }; // left is cond, r is stmt, and els is else
    struct { struct node_t *wcond, *stmts; }; // while
    struct { struct node_t *finit, *fcond, *fstep, *fbody; }; // for
    struct { struct node_t* mbase; int moffset; };   // struct member
    struct { const char* gname; int glen; };   // global variable
    struct { const char* str; int slen; };     // string literal
    struct { struct node_t* funblock; const char* fname; int flen; int nlocal; int nparam; struct type_t* fret; struct var_t* lvars; };
    struct { struct node_t* args; int nargs; const char* cname; int clen; struct func_t* cfunc; };
  };
};

// parse functions defs
static struct node_t* new_arith(struct node_t* l, struct node_t* r, enum node_type_t t);
static struct node_t* new_bin(struct node_t* l, struct node_t* r,enum node_type_t t);
static struct node_t* new_num(long long val);
static struct node_t* new_var(int offset,struct type_t* ty);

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
static void parse_top_lvl(struct parser_t* p);
static struct node_t* parse_factor (struct parser_t* p) ;
static struct node_t* parse_term(struct parser_t* p);
static struct node_t* parse_add(struct parser_t* p) ;
static struct node_t* parse_relational(struct parser_t* p);
static struct node_t* parse_equality(struct parser_t* p);
static struct node_t* parse_expr(struct parser_t* p);
static struct node_t* parse_stmt(struct parser_t* p);
static struct node_t* parse_stmt_list(struct parser_t* p, enum token_type_t stop);
static void check_assign(struct type_t* target, struct node_t* value);
static int is_nonnull(struct node_t* v);
static char* src_where(int pos);
static const char* c_skip_reason(const char* name, int len);
static int always_returns(struct node_t* s);
static struct node_t* make_add(struct node_t* l, struct node_t* r);

static char* found_text(struct parser_t* p);

NORETURN static void fail(const char* msg) {
  report("%s", msg);
}

// error at a node's source span
NORETURN static void fail_at(struct node_t* n, const char* help, const char* msg) {
  report_at(n->pos, n->end, help, "%s", msg);
}

// a name was expected; explain when the word there is reserved
NORETURN static void fail_name(struct parser_t* p, const char* what) {
  int n = p->curr.end - p->curr.pos;
  const char* t = err_src + p->curr.pos;
  if (p->curr.type != TOK_IDENT && n > 0 && my_isalpha(t[0])) {
    char help[128];
    snprintf(help, sizeof help, "pick another name, e.g. '%.*s_'", n > 60 ? 60 : n, t);
    report_help(help, "expected %s, but '%.*s' is a reserved word", what, n, t);
  }
  report("expected %s, found %s", what, found_text(p));
}

static char* type_name(struct type_t* t) {
  char b[256];
  if (t == ty_bool) return strdup("bool");
  switch (t->kind) {
    case TY_INT:   snprintf(b, sizeof b, "%c%d", t->is_signed ? 'i' : 'u', t->size * 8); break;
    case TY_FLOAT: snprintf(b, sizeof b, "f%d", t->size * 8); break;
    case TY_VOID:  snprintf(b, sizeof b, "void"); break;
    case TY_PTR:
      if (t->base->kind == TY_FUNC) { char* bn = type_name(t->base); snprintf(b, sizeof b, "%s%s", bn, t->nonnull ? "!" : ""); free(bn); break; }
      { char* bn = type_name(t->base); snprintf(b, sizeof b, "%s%c", bn, t->nonnull ? '!' : '*'); free(bn); break; }
    case TY_FUNC: {
      char* rn = type_name(t->base);
      int n = snprintf(b, sizeof b, "fn %s(", rn);
      free(rn);
      for (int i = 0; i < t->nparams && n < (int)sizeof b; i++) {
        char* pn = type_name(t->params[i]);
        n += snprintf(b + n, sizeof b - n, "%s%s", i ? ", " : "", pn);
        free(pn);
      }
      if (t->variadic && n < (int)sizeof b) n += snprintf(b + n, sizeof b - n, "%s...", t->nparams ? ", " : "");
      if (n < (int)sizeof b) snprintf(b + n, sizeof b - n, ")");
      break;
    }
    case TY_ARRAY: { char* bn = type_name(t->base); snprintf(b, sizeof b, "%s[%d]", bn, t->arr_len); free(bn); break; }
    case TY_STRUCT: snprintf(b, sizeof b, "%.*s", t->name_len, t->name); break;
  }
  return strdup(b);
}

static char* fmt_msg(const char* f, ...);

// the hint for mixing two types: cast to the wider one
static char* mix_help(struct type_t* a, struct type_t* b) {
  struct type_t* w = a->size >= b->size ? a : b;
  if (a->kind == TY_FLOAT && b->kind != TY_FLOAT) w = a;
  if (b->kind == TY_FLOAT && a->kind != TY_FLOAT) w = b;
  char* wn = type_name(w);
  struct type_t* other = w == a ? b : a;
  char* on = type_name(other);
  return fmt_msg("cast the '%s' side so both match, e.g. (%s)(...)", on, wn);
}

static char* fmt_msg(const char* f, ...) {
  char b[1024];
  va_list ap;
  va_start(ap, f);
  vsnprintf(b, sizeof b, f, ap);
  va_end(ap);
  return strdup(b);
}

static int size_of(struct type_t* t) {
  return t->size;
}

static int same_type(struct type_t* t1,struct type_t* t2) {
  if (t1->kind != t2->kind) return 0;
  if (t1->kind == TY_PTR)   return same_type(t1->base,t2->base);
  if (t1->kind == TY_ARRAY) return t1->arr_len == t2->arr_len && same_type(t1->base, t2->base);
  if (t1->kind == TY_FUNC) {
    if (t1->nparams != t2->nparams || t1->variadic != t2->variadic || !same_type(t1->base, t2->base)) return 0;
    for (int i = 0; i < t1->nparams; i++) if (!same_type(t1->params[i], t2->params[i])) return 0;
    return 1;
  }
  return t1 == t2;
}

static struct token_t peek(struct parser_t* p);

// 'fn' is only a word inside types: fn i32(i32) f; a variable may still be called fn, but kinda cool using fn, it feels now less than a cheap c++ cpy :/
static int is_fn_word(struct parser_t* p, struct token_t t) {
  return t.type == TOK_IDENT && t.len == 2 && t.name[0] == 'f' && t.name[1] == 'n' && !find_named_type(p, t.name, 2);
}

static int is_type_start(struct parser_t* p) {
  if (is_type_tok(p->curr.type)) return 1;
  if (is_fn_word(p, p->curr) && !find_var(p, p->curr.name, p->curr.len)) {
    struct token_t n = peek(p);
    return is_type_tok(n.type) || is_fn_word(p, n) || (n.type == TOK_IDENT && find_named_type(p, n.name, n.len));
  }
  if (p->curr.type != TOK_IDENT || !find_named_type(p, p->curr.name, p->curr.len)) return 0;
  // 'stat' can be a type and a C function: stat(...) is the call
  if (find_func(p, p->curr.name, p->curr.len) && peek(p).type == TOK_LPAREN) return 0;
  return 1;
}

static struct type_t* parse_type (struct parser_t* p) {
  struct type_t* t = ty_int;

  // fn RET(P1, P2, ...): a pointer to a function. Parameter names are allowed and ignored.
  if (is_fn_word(p, p->curr) && is_type_start(p)) {
    advance(p);
    struct type_t* ret = parse_type(p);
    expect(p, TOK_LPAREN, "expected '(' after the return type of 'fn'");
    struct type_t* params[32];
    int np = 0, variadic = 0;
    if (p->curr.type == TOK_VOID && peek(p).type == TOK_RPAREN) advance(p);
    while (p->curr.type != TOK_RPAREN) {
      if (p->curr.type == TOK_ELLIPSIS) { advance(p); variadic = 1; break; }
      if (np == 32) fail("too many parameters (32 at most)");
      struct type_t* pt = parse_type(p);
      if (pt->kind == TY_VOID) fail("a parameter can't be void");
      if (p->curr.type == TOK_IDENT) advance(p);       // a name, for reading only
      params[np++] = pt;
      if (p->curr.type != TOK_COMMA) break;
      advance(p);
    }
    expect(p, TOK_RPAREN, "expected ')' to close the parameters of 'fn'");
    t = ptr_to(func_type(ret, params, np, variadic));
    if (p->curr.type == TOK_NOT) { advance(p); t->nonnull = 1; }
    while (p->curr.type == TOK_STAR || p->curr.type == TOK_NOT) {
      int bang = p->curr.type == TOK_NOT;
      advance(p);
      t = ptr_to(t);
      if (bang) { t->nonnull = 1; break; }
    }
    return t;
  }

  if (p->curr.type == TOK_IDENT) {
    t = find_named_type(p, p->curr.name, p->curr.len);
    if (!t) {
      struct suggest_t sg;
      suggest_start(&sg, p->curr.name, p->curr.len);
      static const char* builtin[] = {"i8","i16","i32","i64","u8","u16","u32","u64","f32","f64","bool","char","void","int"};
      for (unsigned i = 0; i < sizeof builtin / sizeof builtin[0]; i++) suggest_try(&sg, builtin[i], (int)strlen(builtin[i]));
      for (int i = 0; i < p->ntypes; i++) suggest_try(&sg, p->types[i].name, p->types[i].len);
      report_help(suggest_text(&sg), "unknown type '%.*s'", p->curr.len, p->curr.name);
    }
  }
  else {
    if (!is_type_tok(p->curr.type)) {
      report("expected a type, found %s", found_text(p));
    }

    switch(p->curr.type) {
      case TOK_INT:
      case TOK_I32: t = ty_i32; break;
      case TOK_I16: t = ty_i16; break;
      case TOK_I8: t = ty_i8;   break;
      case TOK_I64: t = ty_i64; break;
      case TOK_U32: t = ty_u32; break;
      case TOK_U16: t = ty_u16; break;
      case TOK_U64: t = ty_u64; break;
      case TOK_CHAR:
      case TOK_U8: t = ty_u8;   break;
      case TOK_BOOL: t = ty_bool; break;
      case TOK_VOID: t = ty_void; break;
      case TOK_F32: t = ty_f32; break;
      case TOK_F64: t = ty_f64; break;
      default: break;
    }
  }

  advance(p);

  // self note: this is for evil ptrs like int *******fuck me;
  while (p->curr.type == TOK_STAR || p->curr.type == TOK_NOT) {
    int bang = p->curr.type == TOK_NOT;
    advance(p);
    t = ptr_to(t);
    if (bang) {   // T! : a pointer that is never null
      t->nonnull = 1;
      if (p->curr.type == TOK_STAR || p->curr.type == TOK_NOT) fail("'!' must come last in a type: write 'T*!', not 'T!*'");
      break;
    }
  }

  return t;
}

// u8 grid[3][4] -> array of 3 arrays of 4 u8
static int peek_is_rbracket(struct parser_t* p);

static struct type_t* parse_array_suffix(struct parser_t* p, struct type_t* t) {
  int dims[8];
  int nd = 0;
  while (p->curr.type == TOK_LBRACKET) {
    advance(p);
    //if (p->curr.type != TOK_NUMBER || p->curr.num_val <= 0) fail("array size must be a positive number");
    //if (nd == 8) fail("too many array dimensions");
    //dims[nd++] = (int)p->curr.num_val;

    struct node_t* e = parse_expr(p);

    if (e->type != NODE_NUM || e->fixed) {
      report_at(e->pos, e->end, "use a number, a const, or math on them, e.g. [N * 2]", "array size must be known while compiling");
    }

    long long size = e->num_val;
    if (size <= 0) report_at(e->pos, e->end, "use a size of 1 or more", "array size must be a positive number");
    if (nd == 8) fail("too many array dimensions");
    dims[nd++] = (int)size;

    expect(p, TOK_RBRACKET, "expected ']'");
  }
  if (nd > 0 && (t->kind == TY_VOID || !t->complete)) fail("array of an incomplete type");
  if (nd > 0 && t->kind == TY_PTR && t->nonnull) report_help("use a normal pointer array, e.g. 'Node* items[8]'", "an array cannot hold '%s' (its items start empty)", type_name(t));
  for (int i = nd - 1; i >= 0; i--) t = array_of(t, dims[i]);
  return t;
}

// like parse_array_suffix, but the first size may be left out ('[]'): its length comes from the initializer
static struct type_t* parse_decl_array_suffix(struct parser_t* p, struct type_t* t, int* open) {
  *open = 0;
  if (p->curr.type == TOK_LBRACKET && t->kind == TY_PTR && t->nonnull) report_help("use a normal pointer array, e.g. 'Node* items[8]'", "an array cannot hold '%s' (its items start empty)", type_name(t));
  if (p->curr.type == TOK_LBRACKET && peek_is_rbracket(p)) {
    advance(p);
    advance(p);
    *open = 1;
    struct type_t* rest = parse_array_suffix(p, t);
    if (rest->kind == TY_VOID || !rest->complete) fail("array of an incomplete type");
    return array_of(rest, 1);   // placeholder length, fixed once the values are counted
  }
  return parse_array_suffix(p, t);
}

static void check_object_type(struct type_t* t) {
  if (t->kind == TY_VOID) fail("a variable cannot be void");
  if (!t->complete) fail("variable of an incomplete struct type");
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
  if (l) { n->pos = l->pos; n->end = l->end; }
  if (r && r->end > n->end) n->end = r->end;

  return n;
}

static int is_lit(struct node_t* n) {
  return n->type == NODE_NUM && !n->fixed;
}

static int is_flit(struct node_t* n) {
  return n->type == NODE_FNUM;
}

static int is_anylit(struct node_t* n) {
  return (n->type == NODE_NUM && !n->fixed) || n->type == NODE_FNUM;
}

static int is_float_ty(struct type_t* t) {
  return t->kind == TY_FLOAT;
}

static int is_num_ty(struct type_t* t) {
  return t->kind == TY_INT || t->kind == TY_FLOAT;
}

static struct node_t* new_fnum(double v) {
  struct node_t* n = calloc(1, sizeof(struct node_t));
  n->type = NODE_FNUM;
  n->fnum = v;
  n->ty = ty_f64;
  return n;
}

static int is_lvalue(struct node_t* n) {
  return n->type == NODE_VAR || n->type == NODE_GVAR || n->type == NODE_DEREF || n->type == NODE_MEMBER;
}

static int lit_fits(long long v, struct type_t* t) {
  if (t->kind == TY_PTR) return v == 0;
  if (t->kind == TY_FLOAT) return 1;
  if (t->kind != TY_INT) return 0;
  if (t == ty_bool)      return v == 0 || v == 1;
  if (t->size == 8)      return t->is_signed ? 1 : v >= 0;
  int bits = t->size * 8;
  if (t->is_signed) return v >= -(1LL << (bits - 1)) && v <= (1LL << (bits - 1)) - 1;
  return v >= 0 && v <= (1LL << bits) - 1;
}

static void check_lit_at(long long v, struct type_t* t, int pos, int end) {
  if (lit_fits(v, t)) return;
  char* tn = type_name(t);
  char* help = NULL;
  if (t->kind == TY_INT && t != ty_bool && t->size < 8) {
    int bits = t->size * 8;
    if (t->is_signed) help = fmt_msg("'%s' holds %lld to %lld", tn, -(1LL << (bits - 1)), (1LL << (bits - 1)) - 1);
    else help = fmt_msg("'%s' holds 0 to %lld", tn, (1LL << bits) - 1);
  } else if (t == ty_bool) {
    help = fmt_msg("'bool' holds only 0 and 1");
  } else if (t->kind == TY_PTR) {
    help = fmt_msg("the only number a pointer takes is 0; cast other addresses, e.g. (%s)0x1000", tn);
  }
  report_at(pos, end, help, "literal %lld does not fit in '%s'", v, tn);
}

static void check_lit(long long v, struct type_t* t) {
  check_lit_at(v, t, err_pos, err_end);
}

static void check_lit_node(struct node_t* n, struct type_t* t) {
  if (n->big) {
    if (t == ty_u64 || t->kind == TY_FLOAT) return;
    char* tn = type_name(t);
    report_at(n->pos, n->end, "only 'u64' holds numbers above 9223372036854775807", "literal %llu does not fit in '%s'", (unsigned long long)n->num_val, tn);
  }
  check_lit_at(n->num_val, t, n->pos, n->end);
}

static struct node_t* fold_float(struct node_t* l, struct node_t* r, enum node_type_t t) {
  double a = is_flit(l) ? l->fnum : l->big ? (double)(unsigned long long)l->num_val : (double)l->num_val;
  double b = !r ? 0 : is_flit(r) ? r->fnum : r->big ? (double)(unsigned long long)r->num_val : (double)r->num_val;
  switch (t) {
    case NODE_NEG: return new_fnum(-a);
    case NODE_ADD: return new_fnum(a + b);
    case NODE_SUB: return new_fnum(a - b);
    case NODE_MUL: return new_fnum(a * b);
    case NODE_DIV: return new_fnum(a / b);
    default: return NULL;
  }
}

// a literal result: above 2^63-1 it only fits u64
static struct node_t* new_unum(unsigned long long v) {
  struct node_t* n = new_num((long long)v);
  if (v > 0x7FFFFFFFFFFFFFFFULL) { n->big = 1; n->ty = ty_u64; }
  return n;
}

// a literal's value as sign + magnitude, so u64 values above 2^63-1 and negative numbers can meet
static void lit_sm(struct node_t* n, int* neg, unsigned long long* mag) {
  *neg = !n->big && n->num_val < 0;
  *mag = *neg ? 0ULL - (unsigned long long)n->num_val : (unsigned long long)n->num_val;
}

// -1, 0 or 1: compares two integer literals by their real values (-1 < 18446744073709551615)
static int lit_cmp(struct node_t* l, struct node_t* r) {
  int an, bn;
  unsigned long long am, bm;
  lit_sm(l, &an, &am);
  lit_sm(r, &bn, &bm);
  if (an != bn) return an ? -1 : 1;
  if (am == bm) return 0;
  return (am < bm) != an ? -1 : 1;   // for negatives, the bigger magnitude is the smaller number
}

// a sign + magnitude result as a literal; NULL if no integer type holds it
static struct node_t* sm_num(int neg, unsigned long long mag) {
  if (!neg) return new_unum(mag);
  if (mag > 0x8000000000000000ULL) return NULL;
  return new_num((long long)(0ULL - mag));
}

// literals where one is above 2^63-1, or the signed answer overflowed: work in the real values.
// Sets *over when the answer fits no integer type.
static struct node_t* fold_u64(struct node_t* l, struct node_t* r, enum node_type_t t, int* over) {
  int an, bn = 0;
  unsigned long long a, b = 0, v = 0;
  lit_sm(l, &an, &a);
  if (r) lit_sm(r, &bn, &b);
  struct node_t* res = NULL;
  switch (t) {
    case NODE_SUB: bn = !bn && b != 0; /* a - b is a + (-b) */ /* fall through */
    case NODE_ADD:
      if (an == bn) { if (__builtin_add_overflow(a, b, &v)) { *over = 1; return NULL; } res = sm_num(an, v); }
      else if (a >= b) res = sm_num(an, a - b);
      else res = sm_num(bn, b - a);
      break;
    case NODE_MUL:
      if (__builtin_mul_overflow(a, b, &v)) { *over = 1; return NULL; }
      res = sm_num(v != 0 && an != bn, v);
      break;
    default:
      // the rest need both sides as plain u64 values
      if (an || bn) fail("a negative number can't be combined with a u64 value above 9223372036854775807");
      switch (t) {
        case NODE_DIV:  if (b == 0) return NULL; v = a / b; break;
        case NODE_MOD:  if (b == 0) return NULL; v = a % b; break;
        case NODE_BAND: v = a & b; break;
        case NODE_BOR:  v = a | b; break;
        case NODE_BXOR: v = a ^ b; break;
        case NODE_BNOT: v = ~a; break;
        case NODE_SLL:  if (b > 63) return NULL; v = a << b; if ((v >> b) != a) { *over = 1; return NULL; } break;
        case NODE_SRA:  if (b > 63) return NULL; v = a >> b; break;
        default: *over = 1; return NULL;   // NODE_NEG: -BIG has no value in any type
      }
      res = new_unum(v);
  }
  if (!res) *over = 1;
  return res;
}

static struct node_t* fold(struct node_t* l, struct node_t* r, enum node_type_t t) {
  if (!is_anylit(l) || (r && !is_anylit(r))) return NULL;
  if (is_flit(l) || (r && is_flit(r))) return fold_float(l, r, t);
  if (l->big || (r && r->big)) {
    if ((t == NODE_DIV || t == NODE_MOD) && r && !r->big && r->num_val == 0) return NULL;   // new_arith reports it
    int over = 0;
    struct node_t* u = fold_u64(l, r, t, &over);
    if (over) fail("constant overflow");
    return u;
  }
  long long a = l->num_val, b = r ? r->num_val : 0, v = 0;
  int over = 0;
  switch (t) {
    case NODE_NEG:  over = __builtin_sub_overflow(0, a, &v); break;
    case NODE_BNOT: v = ~a; break;
    case NODE_ADD:  over = __builtin_add_overflow(a, b, &v); break;
    case NODE_SUB:  over = __builtin_sub_overflow(a, b, &v); break;
    case NODE_MUL:  over = __builtin_mul_overflow(a, b, &v); break;
    case NODE_DIV:  if (b == 0) return NULL; v = a / b; break;
    case NODE_MOD:  if (b == 0) return NULL; v = a % b; break;
    case NODE_BAND: v = a & b; break;
    case NODE_BOR:  v = a | b; break;
    case NODE_BXOR: v = a ^ b; break;
    case NODE_SLL:  if (b < 0 || b > 62) return NULL; v = (long long)((unsigned long long)a << b); over = (v >> b) != a; break;
    case NODE_SRA:  if (b < 0 || b > 63) return NULL; v = a >> b; break;
    default: return NULL;
  }
  if (over && (t == NODE_ADD || t == NODE_SUB || t == NODE_MUL || (t == NODE_SLL && a >= 0))) {   // 9223372036854775807 + 1 still fits u64
    int over2 = 0;
    struct node_t* u = fold_u64(l, r, t, &over2);
    if (u && !over2) return u;
  }
  if (over) fail("constant overflow");
  return new_num(v);
}


static struct node_t* new_arith(struct node_t* l, struct node_t* r, enum node_type_t t) {
  struct node_t* f = fold(l, r, t);
  if (f) {
    f->pos = l->pos;
    f->end = r ? r->end : l->end;
    return f;
  }
  int sp = l->pos, se = r ? r->end : l->end;

  if ((t == NODE_DIV || t == NODE_MOD) && r && is_lit(r) && r->num_val == 0 && !r->big && !is_float_ty(l->ty)) {
    report_at(r->pos, r->end, NULL, "division by zero");
  }

  if (is_float_ty(l->ty) || (r && is_float_ty(r->ty))) {
    if (t != NODE_ADD && t != NODE_SUB && t != NODE_MUL && t != NODE_DIV && t != NODE_MOD && t != NODE_NEG) {
      report_at(sp, se, "cast to an integer first if you really mean the bits", "bitwise operators and shifts need integers, not floats");
    }
    if (!is_num_ty(l->ty) || (r && !is_num_ty(r->ty))) report_at(sp, se, NULL, "invalid operands");
    struct type_t* fty;
    if (!r) fty = l->ty;
    else if (is_anylit(l)) fty = r->ty;
    else if (is_anylit(r)) fty = l->ty;
    else if (!same_type(l->ty, r->ty)) {
      char* a = type_name(l->ty); char* b = type_name(r->ty);
      report_at(sp, se, mix_help(l->ty, r->ty), "type mismatch: cannot mix '%s' and '%s'", a, b);
    }
    else fty = l->ty;
    if (!is_float_ty(fty)) {
      char* a = type_name(fty);
      report_at(sp, se, fmt_msg("a float literal needs a float; cast the other side, e.g. (f64)x, or write an integer"), "type mismatch: a float literal cannot mix with '%s'", a);
    }
    struct node_t* fn = new_bin(l, r, t);
    fn->ty = fty;
    return fn;
  }

  if (l->ty->kind != TY_INT || (r && r->ty->kind != TY_INT)) {
    struct type_t* bad = l->ty->kind != TY_INT ? l->ty : r->ty;
    char* bn = type_name(bad);
    const char* help = bad->kind == TY_STRUCT ? "use one of its fields instead" : bad->kind == TY_PTR ? "only + and - work on pointers" : NULL;
    report_at(sp, se, help, "cannot do arithmetic on '%s'", bn);
  }

  struct type_t* ty;
  if (!r || t == NODE_SLL || t == NODE_SRA) {
    ty = l->ty;
  } else if (is_lit(l)) {
    check_lit_node(l, r->ty);
    ty = r->ty;
  } else if (is_lit(r)) {
    check_lit_node(r, l->ty);
    ty = l->ty;
  } else if (!same_type(l->ty, r->ty)) {
    char* a = type_name(l->ty); char* b = type_name(r->ty);
    report_at(sp, se, mix_help(l->ty, r->ty), "type mismatch: cannot mix '%s' and '%s'", a, b);
  } else {
    ty = l->ty;
  }

  if ((t == NODE_DIV || t == NODE_MOD) && r && is_lit(r) && r->num_val == 0) {
    report_at(r->pos, r->end, NULL, "division by zero");
  }
  if ((t == NODE_SLL || t == NODE_SRA) && is_lit(r) && !r->big && (r->num_val < 0 || r->num_val >= ty->size * 8)) {
    char* tn = type_name(ty);
    report_at(r->pos, r->end, fmt_msg("a '%s' has %d bits, so shift by 0 to %d", tn, ty->size * 8, ty->size * 8 - 1),
              "shift by %lld is out of range for '%s'", r->num_val, tn);
  }
  if (ty == ty_bool && t != NODE_BAND && t != NODE_BOR && t != NODE_BXOR) {
    report_at(sp, se, "cast it to a number first, e.g. (i32)flag", "arithmetic on bool");
  }

  struct node_t* n = new_bin(l, r, t);
  n->ty = ty;
  if ((t == NODE_DIV || t == NODE_MOD) && !is_lit(r)) n->where = src_where(r->pos);   // x / y stops on y == 0
  return n;
}

static struct node_t* new_cmp(struct node_t* l, struct node_t* r, enum node_type_t t) {
  int lk = l->ty->kind, rk = r->ty->kind;
  if (lk == TY_FLOAT || rk == TY_FLOAT) {
    if (!is_num_ty(l->ty) || !is_num_ty(r->ty)) report_at(l->pos, r->end, NULL, "cannot compare these values");
    int ok = (is_anylit(l) && is_float_ty(r->ty)) || (is_anylit(r) && is_float_ty(l->ty)) ||
             (is_anylit(l) && is_anylit(r)) || same_type(l->ty, r->ty);
    if (!ok) {
      char* a = type_name(l->ty); char* b = type_name(r->ty);
      report_at(l->pos, r->end, mix_help(l->ty, r->ty), "type mismatch in comparison: '%s' vs '%s'", a, b);
    }
    struct node_t* fn = new_bin(l, r, t);
    fn->ty = ty_bool;
    return fn;
  }
  if ((lk != TY_INT && lk != TY_PTR) || (rk != TY_INT && rk != TY_PTR)) {
    report_at(l->pos, r->end, lk == TY_STRUCT || rk == TY_STRUCT ? "compare the fields one by one" : NULL, "cannot compare these values");
  }
  int lp = lk == TY_PTR, rp = rk == TY_PTR;
  if (lp || rp) {
    int ok = (lp && rp && (same_type(l->ty, r->ty) || l->ty->base->kind == TY_VOID || r->ty->base->kind == TY_VOID)) ||
             (lp && is_lit(r) && r->num_val == 0) ||
             (rp && is_lit(l) && l->num_val == 0);
    if (!ok) {
      char* a = type_name(l->ty); char* b = type_name(r->ty);
      report_at(l->pos, r->end, "pointers compare only with the same pointer type, void*, or 0", "type mismatch in comparison: '%s' vs '%s'", a, b);
    }
  } else if (is_lit(l) && is_lit(r)) {   // 705032704 == 5000000000: decide it now, not in 32 bits
    int c = lit_cmp(l, r), v = 0;
    switch (t) {
      case NODE_EQ: v = c == 0; break;
      case NODE_NE: v = c != 0; break;
      case NODE_LT: v = c < 0; break;
      case NODE_LE: v = c <= 0; break;
      case NODE_GT: v = c > 0; break;
      default:      v = c >= 0; break;
    }
    struct node_t* k = new_num(v);
    k->ty = ty_bool;
    k->fixed = 1;
    k->pos = l->pos; k->end = r->end;
    return k;
  } else if (is_lit(l) && !is_lit(r)) {
    check_lit_node(l, r->ty);
  } else if (is_lit(r) && !is_lit(l)) {
    check_lit_node(r, l->ty);
  } else if (!is_lit(l) && !same_type(l->ty, r->ty)) {
    char* a = type_name(l->ty); char* b = type_name(r->ty);
    report_at(l->pos, r->end, mix_help(l->ty, r->ty), "type mismatch in comparison: '%s' vs '%s'", a, b);
  }
  struct node_t* n = new_bin(l, r, t);
  n->ty = ty_bool;
  return n;
}

static void check_scalar(struct node_t* n) {
  if (n->ty->kind != TY_INT && n->ty->kind != TY_PTR && n->ty->kind != TY_FLOAT) {
    char* tn = type_name(n->ty);
    const char* help = n->ty->kind == TY_VOID ? "a void function returns nothing to use" :
                       n->ty->kind == TY_STRUCT ? "use one of its fields" : NULL;
    report_at(n->pos, n->end, help, "expected a number or a pointer, found '%s'", tn);
  }
}

static struct node_t* new_logic(struct node_t* l, struct node_t* r, enum node_type_t t) {
  check_scalar(l);
  if (r) check_scalar(r);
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
  if (*args > 32) fail("too many args (max 32)");
  return head;
}

static char* func_signature(struct func_t* f) {
  char b[1024];
  char* rn = type_name(f->ret);
  int n = snprintf(b, sizeof b, "%s %.*s(", rn, f->len, f->name);
  for (int i = 0; i < f->nparams && n < (int)sizeof b; i++) {
    char* pn = type_name(f->params[i]);
    n += snprintf(b + n, sizeof b - n, "%s%s", i ? ", " : "", pn);
  }
  if (f->variadic && n < (int)sizeof b) n += snprintf(b + n, sizeof b - n, "%s...", f->nparams ? ", " : "");
  if (n < (int)sizeof b) snprintf(b + n, sizeof b - n, ")");
  return strdup(b);
}

static int is_cmacro_fn(const char* name, int len);
static struct node_t* cmacro_call(struct parser_t* p, const char* name, int len, int pos, int end);

static struct node_t* make_call(struct parser_t* p, const char* name, int len, struct node_t* args, int nargs, int pos) {
  struct func_t* f = find_func(p, name, len);
  for (int hops = 0; f->alias && hops < 16; hops++) { f = &p->funcs[f->alias - 1]; name = f->name; len = f->len; }
  if (nargs < f->nparams || (nargs > f->nparams && !f->variadic)) {
    report_at(pos, p->prev_end, fmt_msg("it is declared as: %s", func_signature(f)),
              "'%.*s' expects %d argument%s, got %d", len, name, f->nparams, f->nparams == 1 ? "" : "s", nargs);
  }
  int k = 0;
  for (struct node_t* a = args; a != NULL; a = a->next, k++) {
    if (k < f->nparams) check_assign(f->params[k], a);
    else check_scalar(a);
  }

  struct node_t* node = calloc(1, sizeof(struct node_t));
  node->type  = NODE_CALL;
  node->cname = name;
  node->clen  = len;
  node->args  = args;
  node->nargs = nargs;
  node->cfunc = f;
  node->ty    = f->ret;
  if (f->sret) {   // the struct result needs a place to land
    node->sret_off = declare_var(p, "", 0, f->ret);
    p->vars[p->nvars - 1].dead = 1;
  }
  f->used = 1;
  return node;
}

// f(x) where f is a value of type 'fn ...'
static struct node_t* make_callptr(struct parser_t* p, struct node_t* fnv, struct node_t* args, int nargs, int pos) {
  struct type_t* ft = fnv->ty->base;
  if (nargs < ft->nparams || (nargs > ft->nparams && !ft->variadic)) {
    char* tn = type_name(fnv->ty);
    report_at(pos, p->prev_end, fmt_msg("its type is: %s", tn),
              "this call expects %d argument%s, got %d", ft->nparams, ft->nparams == 1 ? "" : "s", nargs);
  }
  int k = 0;
  for (struct node_t* a = args; a != NULL; a = a->next, k++) {
    if (k < ft->nparams) check_assign(ft->params[k], a);
    else check_scalar(a);
  }
  struct node_t* node = calloc(1, sizeof(struct node_t));
  node->type = NODE_CALLPTR;
  node->callee = fnv;
  node->args = args;
  node->nargs = nargs;
  node->ty = ft->base;
  node->pos = pos;
  node->end = p->prev_end;
  if (opt_debug && !fnv->ty->nonnull) node->where = src_where(pos);
  return node;
}

static struct node_t* new_num(long long val) {
  struct node_t* n = calloc(1,sizeof(struct node_t));
  n->type = NODE_NUM;
  n->num_val = val;
  n->ty = (val >= -2147483648LL && val <= 2147483647LL) ? ty_int : ty_i64;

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
  p->prev_end = p->curr.end;
  p->curr = lex_token(&(p->lx));
}

static char* found_text(struct parser_t* p) {
  if (p->curr.type == TOK_EOF) return strdup("the end of the file");
  int n = p->curr.end - p->curr.pos;
  if (n > 30) n = 30;
  return fmt_msg("'%.*s'", n, err_src + p->curr.pos);
}

static void expect(struct parser_t* p,enum token_type_t t, const char* msg){
  if (p->curr.type != t) {
    if (t == TOK_SEMI) report_at(p->prev_end, p->prev_end + 1, "every statement ends with ';'", "%s", msg);
    report("%s, found %s", msg, found_text(p));
  }
  advance(p);
}

// arrays turn into a pointer to their first element when used as a value
static struct node_t* decay(struct node_t* n) {
  if (n->ty->kind != TY_ARRAY) return n;
  struct node_t* a = new_bin(n, NULL, NODE_ADDR);
  a->ty = ptr_to(n->ty->base);
  a->pos = n->pos;
  a->end = n->end;
  return a;
}

static struct node_t* new_deref(struct node_t* ptr) {
  if (ptr->ty->kind != TY_PTR) {
    char* tn = type_name(ptr->ty);
    report_at(ptr->pos, ptr->end, NULL, "cannot dereference a non-pointer ('%s')", tn);
  }
  if (ptr->ty->base->kind == TY_VOID) fail_at(ptr, "cast it to a real pointer type first, e.g. (u8*)p", "cannot dereference a void*");
  if (ptr->ty->base->kind == TY_FUNC) fail_at(ptr, "call it instead: f(...)", "cannot dereference a 'fn' value");
  struct node_t* n = new_bin(ptr, NULL, NODE_DEREF);
  n->ty = ptr->ty->base;                       // *(int*) is int
  if (opt_debug) n->where = src_where(ptr->pos);
  return n;
}

static struct node_t* new_member(struct parser_t* p, struct node_t* base) {
  if (base->ty->kind != TY_STRUCT) {
    char* tn = type_name(base->ty);
    const char* help = base->ty->kind == TY_PTR && base->ty->base->kind == TY_STRUCT ? "this is a pointer: use '->' instead of '.'" : NULL;
    report_at(base->pos, base->end, help, "'.' needs a struct, found '%s'", tn);
  }
  if (p->curr.type != TOK_IDENT) fail_name(p, "a field name");
  struct type_t* st = base->ty;
  for (int i = 0; i < st->nfields; i++) {
    struct field_t* f = &st->fields[i];
    if (name_eq(f->name, f->len, p->curr.name, p->curr.len)) {
      advance(p);
      struct node_t* n = calloc(1, sizeof(struct node_t));
      n->type = NODE_MEMBER;
      n->mbase = base;
      n->moffset = f->offset;
      n->ty = f->ty;
      n->mbit = f->bit;
      n->mwidth = f->width;
      n->munaligned = f->ty->align > 1 && (f->offset % f->ty->align != 0 || st->align < f->ty->align);
      return n;
    }
  }
  struct suggest_t sg;
  suggest_start(&sg, p->curr.name, p->curr.len);
  for (int i = 0; i < st->nfields; i++) suggest_try(&sg, st->fields[i].name, st->fields[i].len);
  report_help(suggest_text(&sg), "struct '%.*s' has no field '%.*s'", st->name_len, st->name, p->curr.len, p->curr.name);
}

static struct node_t* parse_primary_inner(struct parser_t* p);

static struct node_t* parse_primary(struct parser_t* p) {
  int start = p->curr.pos;
  struct node_t* n = parse_primary_inner(p);
  n->pos = start;
  n->end = p->prev_end;
  return n;
}

static void suggest_names(struct parser_t* p, struct suggest_t* sg, int want_funcs, int want_vars) {
  if (want_vars) {
    for (int i = 0; i < p->nvars; i++) if (!p->vars[i].dead) suggest_try(sg, p->vars[i].name, p->vars[i].len);
    for (int i = 0; i < p->nglobals; i++) suggest_try(sg, p->globals[i].name, p->globals[i].len);
    for (int i = 0; i < p->nconsts; i++) suggest_try(sg, p->consts[i].name, p->consts[i].len);
  }
  if (want_funcs) {
    for (int i = 0; i < p->nfuncs; i++) suggest_try(sg, p->funcs[i].name, p->funcs[i].len);
  }
}

static struct node_t* parse_primary_inner(struct parser_t* p) {
  if (p->curr.type == TOK_NUMBER) {
    struct node_t* n = new_num(p->curr.num_val);
    if (p->curr.big) { n->big = 1; n->ty = ty_u64; }
    advance(p);
    return n;
  }
  
  if (p->curr.type == TOK_TRUE || p->curr.type == TOK_FALSE) {
    struct node_t* n = new_num(p->curr.type == TOK_TRUE);
    n->ty = ty_bool;
    n->fixed = 1;
    advance(p);
    return n;
  }

  if (p->curr.type == TOK_NULL) {
    struct node_t* n = new_num(0);
    n->ty = ptr_to(ty_void);
    n->fixed = 1;
    advance(p);
    return n;
  }

  if (p->curr.type == TOK_FLOAT) {
    struct node_t* n = new_fnum(p->curr.fval);
    advance(p);
    return n;
  }

  if (p->curr.type == TOK_STRING) {
    struct node_t* n = calloc(1, sizeof(struct node_t));
    n->type = NODE_STR;
    n->str = p->curr.name;
    n->slen = p->curr.len;
    n->ty = ptr_to(ty_u8);
    advance(p);
    return n;
  }

  if (p->curr.type == TOK_SIZEOF) {
    advance(p);
    expect(p, TOK_LPAREN, "expected '(' after sizeof");
    int size;
    if (is_type_start(p)) {
      struct type_t* t = parse_type(p);
      t = parse_array_suffix(p, t);
      size = t->size;
    } else {
      struct node_t* e = parse_expr(p);
      if (e->type == NODE_ADDR && e->left->ty->kind == TY_ARRAY) size = e->left->ty->size;
      else size = e->ty->size;
    }
    expect(p, TOK_RPAREN, "expected ')'");
    return new_num(size);
  }

  if (p->curr.type == TOK_IDENT) {
    const char* tname = p->curr.name;
    int tlen = p->curr.len;
    int tpos = p->curr.pos, tend = p->curr.end;
    advance(p);                                   // consume the name

    struct var_t* fv = find_var(p, tname, tlen);
    if (!fv && !find_func(p, tname, tlen)) fv = find_global(p, tname, tlen);
    int via_value = p->curr.type == TOK_LPAREN && fv && is_fnptr(fv->ty);   // cb(x): parse_postfix makes the call
    if (p->curr.type == TOK_LPAREN && !via_value && !find_func(p, tname, tlen) && is_cmacro_fn(tname, tlen))
      return cmacro_call(p, tname, tlen, tpos, tend);   // MIN(a, b), SDL_BUTTON(1): a C function-like macro
    if (p->curr.type == TOK_LPAREN && !via_value) {
      if (!find_func(p, tname, tlen)) {
        const char* why = c_skip_reason(tname, tlen);
        if (why) report_at(tpos, tend, why, "'%.*s' is in a C header, but nullC can't call it yet", tlen, tname);
        struct suggest_t sg;
        suggest_start(&sg, tname, tlen);
        suggest_names(p, &sg, 1, 0);
        char* help = suggest_text(&sg);
        if (!help) help = "define or declare it above this call (a prototype ends with ';'), or import the file that has it";
        report_at(tpos, tend, help, "undeclared function '%.*s'", tlen, tname);
      }
      if (find_func(p, tname, tlen)->getter)
        report_at(tpos, tend, "use it without ()", "'%.*s' is a C macro for a value, not a function", tlen, tname);
      int n;
      struct node_t* args = parse_args(p, &n);
      return make_call(p, tname, tlen, args, n, tpos);
    }

    struct var_t* v = find_var(p, tname, tlen);
    if (v) return new_var(v->offset,v->ty);
    struct var_t* g = find_global(p, tname, tlen);
    if (g && g->sym) return new_gvar(g->sym, (int)strlen(g->sym), g->ty);
    if (g) return new_gvar(tname, tlen, g->ty);
    struct const_t* c = find_const(p, tname, tlen);
    struct func_t* mg = c ? NULL : find_func(p, tname, tlen);
    if (mg && mg->getter) {           // a C macro like errno or RAYWHITE: its generated helper gives the value
      struct node_t* call = make_call(p, tname, tlen, NULL, 0, tpos);
      call->pos = tpos; call->end = tend;
      return mg->getter == 2 ? new_deref(call) : call;
    }
    //if (c) return c->is_float ? new_fnum(c->fval) : new_num(c->val);
    if (c) {
      if (c->is_float) return new_fnum(c->fval);
      struct node_t* n = new_num(c->val);
      if (c->is_bool) { n->ty = ty_bool; n->fixed = 1; }
      if (c->cty) n->ty = c->cty;
      if (c->big || (c->cty == ty_u64 && c->val < 0)) { n->big = 1; n->ty = ty_u64; }   // UINT64_MAX, 0xcbf29ce484222325...
      return n;
    }

    struct func_t* fr = find_func(p, tname, tlen);
    if (fr) {   // a function as a value: fn i32(i32) f := twice;
      for (int hops = 0; fr->alias && hops < 16; hops++) fr = &p->funcs[fr->alias - 1];
      if (fr->wrap)
        report_at(tpos, tend, "wrap it in a nullC function and use that one",
                  "'%.*s' is called through a generated C helper, so it has no address nullC can take", tlen, tname);
      for (int i = 0; i < fr->nparams; i++)
        if (fr->params[i]->kind == TY_STRUCT)
          report_at(tpos, tend, "pass a pointer to the struct instead", "a function that takes a struct by value can't be used as a 'fn' value yet");
      if (fr->ret->kind == TY_STRUCT)
        report_at(tpos, tend, "return it through a pointer instead", "a function that returns a struct can't be used as a 'fn' value yet");
      struct node_t* n = calloc(1, sizeof(struct node_t));
      n->type = NODE_FUNCREF;
      n->gname = fr->name;
      n->glen = fr->len;
      n->ty = ptr_to(func_type(fr->ret, fr->params, fr->nparams, fr->variadic));
      n->ty->nonnull = 1;
      n->pos = tpos;
      n->end = tend;
      fr->used = 1;
      return n;
    }

    struct suggest_t sg;
    suggest_start(&sg, tname, tlen);
    suggest_names(p, &sg, 0, 1);
    char* help = suggest_text(&sg);
    report_at(tpos, tend, help, "undeclared variable '%.*s'", tlen, tname);
  }

  if (p->curr.type == TOK_LPAREN) {
    advance(p);

    if (is_type_start(p)) {
      struct type_t* ty = parse_type(p);
      expect(p, TOK_RPAREN, "expected ')' after cast type");
      struct node_t* child = parse_factor(p);
      int ck = child->ty->kind, tk = ty->kind;
      if ((ck != TY_INT && ck != TY_PTR && ck != TY_FLOAT) || (tk != TY_INT && tk != TY_PTR && tk != TY_FLOAT)) fail("can only cast numbers and pointers");
      if ((ck == TY_FLOAT && tk == TY_PTR) || (ck == TY_PTR && tk == TY_FLOAT)) fail("cannot cast between floats and pointers");
      if (tk == TY_PTR && ty->nonnull && !is_nonnull(child))
        report_at(child->pos, child->end, "a cast cannot make a pointer non-null; use '?\?', e.g.  p ?\? return;", "cannot cast '%s' to '%s'", type_name(child->ty), type_name(ty));
      struct node_t* c = new_bin(child, NULL, NODE_CAST);
      c->ty = ty;
      return c;
    }

    struct node_t* n = parse_expr(p);
    expect(p, TOK_RPAREN, "expected ')'");
    return n;
  }

  report("expected a value, found %s", found_text(p));
}

static struct node_t* parse_postfix(struct parser_t* p) {
  int start = p->curr.pos;
  struct node_t* n = parse_primary(p);

  for (;;) {
    n->pos = start;
    n->end = p->prev_end;
    if (p->curr.type == TOK_LBRACKET) {
      advance(p);
      struct node_t* idx = parse_expr(p);
      expect(p, TOK_RBRACKET, "expected ']'");
      struct node_t* base = decay(n);
      if (base->ty->kind != TY_PTR) fail("only arrays and pointers can be indexed");
      if (idx->ty->kind != TY_INT) fail("an index must be an integer");
      n = new_deref(make_add(base, idx));
      continue;
    }

    if (p->curr.type == TOK_DOT) {
      advance(p);
      n = new_member(p, n);
      continue;
    }

    if (p->curr.type == TOK_ARROW) {
      advance(p);
      if (n->ty->kind != TY_PTR || n->ty->base->kind != TY_STRUCT) fail("'->' needs a pointer to a struct");
      n = new_member(p, new_deref(n));
      continue;
    }

    if (p->curr.type == TOK_LPAREN && is_fnptr(n->ty)) {
      int k;
      struct node_t* args = parse_args(p, &k);
      n = make_callptr(p, n, args, k, start);
      continue;
    }

    break;
  }

  n->pos = start;
  n->end = p->prev_end;
  return decay(n);
}

static struct node_t* parse_unary(struct parser_t* p);

// unary operators: the node spans from the operator to the end of its operand
static struct node_t* parse_factor (struct parser_t* p) {
  int start = p->curr.pos;
  struct node_t* n = parse_unary(p);
  if (n->pos > start || n->end == 0) {
    n->pos = start;
    n->end = p->prev_end;
  }
  return n;
}

static struct node_t* parse_unary(struct parser_t* p) {
  if (p->curr.type == TOK_MINUS) {
    advance(p);
    struct node_t* child = parse_factor(p);
    if (child->type == NODE_NUM && child->big && (unsigned long long)child->num_val == 0x8000000000000000ULL) {
      struct node_t* m = new_num((long long)0x8000000000000000ULL);   // -9223372036854775808: the smallest i64
      m->pos = child->pos - 1; m->end = child->end;
      return m;
    }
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

  if (p->curr.type == TOK_STAR) {                  // *e
    advance(p);
    struct node_t* child = parse_factor(p);
    return new_deref(child);
  }

  if (p->curr.type == TOK_BAND) {                  // &e
    advance(p);
    struct node_t* child = parse_factor(p);
    if (child->type == NODE_ADDR && child->left->ty->kind == TY_ARRAY) return child;   // &arr is the array's address
    if (!is_lvalue(child)) fail("cannot take the address of this expression");
    if (child->type == NODE_MEMBER && child->mwidth) fail_at(child, "copy it into a variable first", "cannot take the address of a bitfield");
    struct node_t* n = new_bin(child, NULL, NODE_ADDR);
    n->ty = ptr_to(child->ty);                 // &(int) is int*
    return n;
  }

  return parse_postfix(p);
}


static struct node_t* make_add(struct node_t* l, struct node_t* r) {
  if (is_num_ty(l->ty) && is_num_ty(r->ty)) return new_arith(l, r, NODE_ADD);
  if (l->ty->kind == TY_INT && r->ty->kind == TY_PTR) { struct node_t* t = l; l = r; r = t; }
  if (l->ty->kind == TY_PTR && r->ty->kind == TY_PTR) fail("cannot add two pointers");
  if (l->ty->kind != TY_PTR || r->ty->kind != TY_INT) fail("cannot add these values");
  if (l->ty->base->kind == TY_VOID) fail("pointer arithmetic on void*, cast it first");
  if (l->ty->base->kind == TY_FUNC) fail("no arithmetic on 'fn' values");
  struct node_t* scaled = new_bin(r, new_num(size_of(l->ty->base)), NODE_MUL);
  scaled->ty = ty_i64;
  struct node_t* n = new_bin(l, scaled, NODE_ADD);
  n->ty = l->ty;
  return n;
}

static struct node_t* make_sub(struct node_t* l, struct node_t* r) {
  if (is_num_ty(l->ty) && is_num_ty(r->ty)) return new_arith(l, r, NODE_SUB);
  if (l->ty->kind == TY_INT && r->ty->kind == TY_PTR) fail("cannot subtract a pointer from an int");
  if (l->ty->kind != TY_PTR) fail("cannot subtract these values");
  if (l->ty->base->kind == TY_VOID) fail("pointer arithmetic on void*, cast it first");
  if (r->ty->kind == TY_INT) {
    struct node_t* scaled = new_bin(r, new_num(size_of(l->ty->base)), NODE_MUL);
    scaled->ty = ty_i64;
    struct node_t* n = new_bin(l, scaled, NODE_SUB);
    n->ty = l->ty;
    return n;
  }
  if (r->ty->kind != TY_PTR || !same_type(l->ty, r->ty)) fail("cannot subtract these pointers");
  struct node_t* bytes = new_bin(l, r, NODE_SUB);
  bytes->ty = ty_i64;
  struct node_t* n = new_bin(bytes, new_num(size_of(l->ty->base)), NODE_DIV);
  n->ty = ty_i64;
  return n;
}

static struct node_t* parse_assign_value(struct parser_t* p, struct node_t* lhs) {
  enum token_type_t op = p->curr.type;

  if (op == TOK_ASSIGN) {
    advance(p);
    return parse_expr(p);
  }

  // a[f()] += 1 must call f() once: the value reads the target through the address the store uses
  struct node_t* target = calloc(1, sizeof(struct node_t));
  target->type = NODE_CACHED;
  target->left = lhs;
  target->ty = lhs->ty;
  target->pos = lhs->pos;
  target->end = lhs->end;

  if (op == TOK_INC) { advance(p); return make_add(target, new_num(1)); }
  if (op == TOK_DEC) { advance(p); return make_sub(target, new_num(1)); }

  if (op != TOK_PLUS_ASSIGN && op != TOK_MINUS_ASSIGN && op != TOK_STAR_ASSIGN &&
      op != TOK_SLASH_ASSIGN && op != TOK_PERCENT_ASSIGN && op != TOK_BAND_ASSIGN &&
      op != TOK_BOR_ASSIGN && op != TOK_BXOR_ASSIGN && op != TOK_SHL_ASSIGN && op != TOK_SHR_ASSIGN) {
    report("expected ':='\n");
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
    case TOK_SHL_ASSIGN:     return new_arith(target, r, NODE_SLL);
    case TOK_SHR_ASSIGN:     return new_arith(target, r, NODE_SRA);
    default:                 return new_arith(target, r, NODE_BXOR);
  }
}

// "file.nc:12" for a source position, used in messages the program prints while running
static char* src_where(int pos) {
  int line = 1;
  for (int i = 0; i < pos && err_src[i]; i++) if (err_src[i] == '\n') line++;
  return fmt_msg("%s:%d", err_file, line);
}

// can this value never be null? (a T!, an &address, or a "string")
// &x, &arr[i], &s.f are never null; &p[i] and &p->f only when p isn't
static int addr_nonnull(struct node_t* v) {
  switch (v->type) {
    case NODE_VAR: case NODE_GVAR: case NODE_STR: return 1;
    case NODE_MEMBER: return addr_nonnull(v->mbase);
    case NODE_DEREF: return is_nonnull(v->left);
    default: return 0;
  }
}

// this fucked me so bad
static int is_nonnull(struct node_t* v) {
  if (v->ty->kind == TY_PTR && v->ty->nonnull) return 1;
  if (v->type == NODE_CACHED) return is_nonnull(v->left);
  if (v->type == NODE_STR) return 1;
  if (v->type == NODE_ADDR) return addr_nonnull(v->left);
  if ((v->type == NODE_ADD || v->type == NODE_SUB) && v->ty->kind == TY_PTR) {   // p + i: as non-null as p
    struct node_t* ptr = v->left->ty->kind == TY_PTR ? v->left : v->right;
    return ptr && ptr->ty->kind == TY_PTR && is_nonnull(ptr);
  }
  return 0;
}

// a T! only takes values that can never be null
static void check_nonnull(struct type_t* target, struct node_t* value) {
  if (target->kind != TY_PTR || !target->nonnull || is_nonnull(value)) return;
  char* want = type_name(target);
  if (value->type == NODE_NUM && value->num_val == 0)
    report_at(value->pos, value->end, fmt_msg("use '%.*s*' if it can be null", (int)strlen(want) - 1, want), "'%s' can never be null", want);
  if (value->ty->kind != TY_PTR) return;   // check_assign reports the type mismatch
  char* got = type_name(value->ty);
  report_at(value->pos, value->end, "handle null with '?\?', e.g.  ... ?\? return;  or  ... ?\? exit(1);",
            "'%s' might be null, but '%s' can never be null", got, want);
}

static void check_assign(struct type_t* target, struct node_t* value) {
  if (target->kind == TY_ARRAY) fail("cannot assign to an array, assign its elements");
  if (value->ty->kind == TY_VOID) fail_at(value, "a void function returns nothing; call it on its own line", "a void function has no value");
  check_nonnull(target, value);
  if (same_type(target, value->ty)) return;
  if (target->kind == TY_PTR && value->type == NODE_NUM && value->num_val == 0) return;
  if (target->kind == TY_PTR && value->ty->kind == TY_PTR &&
      (target->base->kind == TY_VOID || value->ty->base->kind == TY_VOID)) return;
  if (target->kind == TY_INT && is_lit(value)) { check_lit_node(value, target); return; }
  if (target->kind == TY_FLOAT && is_anylit(value)) return;

  char* want = type_name(target);
  char* got = type_name(value->ty);
  int tk = target->kind, vk = value->ty->kind;
  char* help = NULL;
  if (is_flit(value) && tk == TY_INT) help = fmt_msg("write an integer, or cast: (%s)%g", want, value->fnum);
  else if ((tk == TY_INT || tk == TY_FLOAT) && (vk == TY_INT || vk == TY_FLOAT)) help = fmt_msg("use a cast: (%s)(...)", want);
  else if (tk == TY_PTR && vk == TY_PTR) help = fmt_msg("cast the pointer if you mean it: (%s)(...)", want);
  else if ((tk == TY_PTR && vk == TY_INT) || (tk == TY_INT && vk == TY_PTR)) help = fmt_msg("converting between numbers and pointers needs a cast: (%s)(...)", want);
  report_at(value->pos, value->end, help, "type mismatch: expected '%s', found '%s'", want, got);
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

  while (p->curr.type == TOK_PLUS || p->curr.type == TOK_MINUS) {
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

  while (p->curr.type == TOK_BRSHIFT || p->curr.type == TOK_BLSHIFT) {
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

  while (p->curr.type == TOK_GT || p->curr.type == TOK_GE || p->curr.type == TOK_LT || p->curr.type == TOK_LE) {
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

// does this statement never finish normally? (it returns, breaks, continues or exits)
static int never_falls_through(struct node_t* s) {
  if (!s) return 0;
  if (s->type == NODE_BREAK || s->type == NODE_CONTINUE || always_returns(s)) return 1;
  if (s->type == NODE_BLOCK) { for (struct node_t* c = s->left; c; c = c->next) if (never_falls_through(c)) return 1; return 0; }
  if (s->type == NODE_IF) return s->els && never_falls_through(s->then) && never_falls_through(s->els);
  return 0;
}

// what comes after '??': return / break / continue / { block } / a value / a void call like exit(1)
static struct node_t* parse_coalesce(struct parser_t* p, struct node_t* left) {
  int pos = p->curr.pos;
  advance(p);   // '??'
  if (left->ty->kind != TY_PTR) report_at(left->pos, left->end, "'?\?' checks a pointer for null", "'?\?' needs a pointer, found '%s'", type_name(left->ty));

  struct node_t* n = calloc(1, sizeof(struct node_t));
  n->type = NODE_COALESCE;
  n->cond = left;
  n->pos = left->pos;
  n->where = src_where(pos);

  struct type_t* res = calloc(1, sizeof(struct type_t));
  *res = *left->ty;
  res->nonnull = 1;
  n->ty = res;

  if (p->curr.type == TOK_RET) {
    if (p->in_defer) fail("cannot return from inside a defer");
    advance(p);
    struct node_t* val = NULL;
    if (p->curr.type != TOK_SEMI && p->curr.type != TOK_RPAREN && p->curr.type != TOK_COMMA) {
      if (p->cur_ret->kind == TY_VOID) fail("a void function cannot return a value");
      val = parse_or(p);
      check_assign(p->cur_ret, val);
    } else if (p->cur_ret->kind != TY_VOID) fail("this function must return a value: ?\? return <value>");
    n->els = new_bin(val, NULL, NODE_RET);
  }
  else if (p->curr.type == TOK_BREAK || p->curr.type == TOK_CONTINUE) {
    if (p->loop_depth == 0) fail("break/continue outside of a loop");
    if (p->in_defer && p->loop_depth <= p->defer_loop_base) fail("cannot break or continue out of a defer");
    n->els = new_bin(NULL, NULL, p->curr.type == TOK_BREAK ? NODE_BREAK : NODE_CONTINUE);
    advance(p);
  }
  else if (p->curr.type == TOK_LBRACE) {
    n->els = parse_stmt(p);
    if (!never_falls_through(n->els))
      report_at(pos, p->prev_end, "end the block with return, break, continue or exit(...)", "the block after '?\?' must not continue past its end");
  }
  else {
    struct node_t* v = parse_or(p);
    if (v->ty->kind == TY_VOID) {
      if (v->type != NODE_CALL && v->type != NODE_CALLPTR) fail("expected a value after '?\?'");
      n->els = v;   // exit(1), panic(...): if it ever returns, the program stops
    } else {
      struct type_t* want = calloc(1, sizeof(struct type_t));
      *want = *left->ty;
      want->nonnull = 0;
      check_assign(want, v);
      n->then = v;
      res->nonnull = is_nonnull(v);
    }
  }
  n->end = p->prev_end;
  return n;
}

static struct node_t* parse_expr(struct parser_t* p) {
  struct node_t* left = parse_or(p);
  while (p->curr.type == TOK_QQ) left = parse_coalesce(p, left);
  return left;
}

//==== statements =====================================================================

// T name;   T name := value;   T name[4];   (no ';')
//==== array initializers: { 1, 2, 3 }, nested lists, and "text" for u8 arrays =========

struct init_t {
  struct node_t* expr;      // a single value (NULL for a { ... } list)
  struct init_t** kids;     // the values of a { ... } list
  int n;
  int pos, end;             // source span, for errors
};

static struct init_t* parse_init(struct parser_t* p) {
  struct init_t* in = calloc(1, sizeof(struct init_t));
  in->pos = p->curr.pos;
  if (p->curr.type != TOK_LBRACE) {
    in->expr = parse_expr(p);
    in->end = p->prev_end;
    return in;
  }
  advance(p);
  int cap = 8;
  in->kids = malloc(sizeof(struct init_t*) * cap);
  while (p->curr.type != TOK_RBRACE) {
    if (in->n == cap) { cap *= 2; in->kids = realloc(in->kids, sizeof(struct init_t*) * cap); }
    in->kids[in->n++] = parse_init(p);
    if (p->curr.type == TOK_COMMA) { advance(p); continue; }
    if (p->curr.type != TOK_RBRACE) report("expected ',' or '}' in the list of values, found %s", found_text(p));
  }
  advance(p);
  in->end = p->prev_end;
  return in;
}

static int is_text_array(struct type_t* t) {
  return t->kind == TY_ARRAY && t->base->kind == TY_INT && t->base->size == 1 && t != ty_bool;
}

static int is_string_init(struct init_t* in) {
  return in->expr && in->expr->type == NODE_STR;
}

// how many elements an initializer gives the outermost array (for 'name[]')
static int init_length(struct init_t* in, struct type_t* ty) {
  if (is_string_init(in) && is_text_array(ty)) return in->expr->slen + 1;
  if (in->expr) report_at(in->pos, in->end, "write the values in braces, e.g. { 1, 2, 3 }", "an array needs a list of values");
  if (in->n == 0) report_at(in->pos, in->end, "give it at least one value, or write the size: i32 a[10];", "cannot work out the length of an empty array");
  return in->n;
}

// check an initializer against a type; call leaf(ctx, flat_index, element_type, value) for every value
typedef void (*init_leaf_fn)(void* ctx, int index, struct type_t* ty, struct node_t* value);

static int scalar_count(struct type_t* t) {
  int n = 1;
  while (t->kind == TY_ARRAY) { n *= t->arr_len; t = t->base; }
  return n;
}

static void walk_init(struct init_t* in, struct type_t* ty, int base, init_leaf_fn leaf, void* ctx) {
  if (ty->kind == TY_ARRAY) {
    if (is_string_init(in) && is_text_array(ty)) {
      int n = in->expr->slen;
      if (n + 1 > ty->arr_len) {
        report_at(in->pos, in->end, fmt_msg("make the array at least %d long (the text plus its ending 0), or write u8 name[] to size it automatically", n + 1),
                  "text of %d characters does not fit in '%s'", n, type_name(ty));
      }
      for (int i = 0; i < n; i++) {
        struct node_t* c = new_num((unsigned char)in->expr->str[i]);
        c->pos = in->pos; c->end = in->end;
        check_assign(ty->base, c);
        leaf(ctx, base + i, ty->base, c);
      }
      return;   // the rest, including the ending 0, stays zero
    }
    if (in->expr) {
      report_at(in->pos, in->end, "write the values in braces, e.g. { 1, 2, 3 }", "'%s' needs a list of values", type_name(ty));
    }
    if (ty->base->kind == TY_ARRAY) {
      for (int i = 0; i < in->n; i++) {
        struct init_t* row = in->kids[i];
        if (row->expr && !(is_string_init(row) && is_text_array(ty->base))) {
          report_at(row->pos, row->end, "give each row its own braces: {{1, 2}, {3, 4}}",
                    "'%s' is an array of rows, so each value here must be a row '%s'", type_name(ty), type_name(ty->base));
        }
      }
    }
    if (in->n > ty->arr_len) {
      struct init_t* extra = in->kids[ty->arr_len];
      report_at(extra->pos, extra->end, fmt_msg("'%s' holds %d values; make it bigger, or write [] to size it automatically", type_name(ty), ty->arr_len),
                "too many values: %d given", in->n);
    }
    int step = scalar_count(ty->base);
    for (int i = 0; i < in->n; i++) walk_init(in->kids[i], ty->base, base + i * step, leaf, ctx);
    return;
  }
  if (!in->expr) {
    if (ty->kind == TY_STRUCT) report_at(in->pos, in->end, "set its fields one by one for now: p.x := 1;", "struct values in braces are not supported yet");
    report_at(in->pos, in->end, NULL, "unexpected list of values: '%s' holds a single value", type_name(ty));
  }
  check_assign(ty, in->expr);
  leaf(ctx, base, ty, in->expr);
}

// locals: zero the array, then one assignment per value
struct local_init_ctx { struct node_t* elems; struct node_t* tail; struct node_t* var; };

static void local_init_leaf(void* vctx, int index, struct type_t* ty, struct node_t* value) {
  struct local_init_ctx* c = vctx;
  struct node_t* first = new_bin(c->var, NULL, NODE_ADDR);           // &array as a pointer to its first scalar
  first->ty = ptr_to(ty);
  struct node_t* target = new_deref(make_add(first, new_num(index)));
  struct node_t* a = new_bin(target, value, NODE_ASSIGN);
  if (!c->elems) c->elems = a; else c->tail->next = a;
  c->tail = a;
}

// globals: every value must be a constant; they are written straight into the program's data
static void global_init_leaf(void* vctx, int index, struct type_t* ty, struct node_t* value) {
  struct node_t** vals = vctx;
  (void)ty;
  if (value->type != NODE_NUM && value->type != NODE_FNUM && value->type != NODE_STR) {
    report_at(value->pos, value->end, "use a number, a character, or \"text\" here; compute other values inside a function",
              "a global's values must be constants");
  }
  vals[index] = value;
}

static struct node_t* parse_decl(struct parser_t* p) {
  struct type_t* ty = parse_type(p);
  if (p->curr.type != TOK_IDENT) fail_name(p, "a variable name");

  const char* name = p->curr.name;
  int len = p->curr.len;
  int name_pos = p->curr.pos, name_end = p->curr.end;
  advance(p);
  int open = 0;
  ty = parse_decl_array_suffix(p, ty, &open);
  check_object_type(ty);

  struct node_t* value = NULL;
  struct init_t* list = NULL;
  if (p->curr.type == TOK_ASSIGN) {
    advance(p);
    if (p->curr.type == TOK_LBRACE || (ty->kind == TY_ARRAY && p->curr.type == TOK_STRING)) {
      list = parse_init(p);
      if (open) ty = array_of(ty->base, init_length(list, ty));
    } else {
      value = parse_expr(p);
      if (ty->kind == TY_ARRAY) report_at(value->pos, value->end, "write the values in braces, e.g. { 1, 2, 3 }", "an array needs a list of values");
      check_assign(ty, value);
    }
  }
  if (ty->kind == TY_PTR && ty->nonnull && !value) {
    report_at(name_pos, name_end, fmt_msg("give it a value: %s %.*s := ... ;", type_name(ty), len, name), "'%.*s' is a '%s', so it needs a value right away", len, name, type_name(ty));
  }
  if (open && !list) {
    report_at(name_pos, name_end, "give it a size, i32 a[10];, or values, i32 a[] := {1, 2, 3};", "'%.*s[]' needs values to work out its length", len, name);
  }

  int offset = declare_var(p,name,len,ty);
  struct node_t* decl = new_bin(new_var(offset,ty),value,NODE_ASSIGN);
  if (!list) return decl;

  if (ty->kind != TY_ARRAY) {
    if (ty->kind == TY_STRUCT) report_at(list->pos, list->end, "set its fields one by one for now: p.x := 1;", "struct values in braces are not supported yet");
    report_at(list->pos, list->end, NULL, "unexpected list of values: '%s' holds a single value", type_name(ty));
  }
  struct local_init_ctx ctx = { NULL, NULL, new_var(offset, ty) };
  walk_init(list, ty, 0, local_init_leaf, &ctx);
  decl->next = ctx.elems;
  struct node_t* block = calloc(1, sizeof(struct node_t));
  block->type = NODE_BLOCK;
  block->left = decl;
  return block;
}

// a declaration, an assignment, x++, or a call (no ';')
static struct token_t peek(struct parser_t* p) {
  struct lexer_t tmp = p->lx;
  int sp = err_pos, se = err_end, sl = err_line;
  struct token_t t = lex_token(&tmp);
  err_pos = sp; err_end = se; err_line = sl;
  return t;
}

static int peek_is_rbracket(struct parser_t* p) {
  return peek(p).type == TOK_RBRACKET;
}

static struct node_t* parse_simple(struct parser_t* p) {
  if (is_type_start(p)) return parse_decl(p);

  // 'Foo x ...' where Foo is not a type: a declaration with an unknown type
  if (p->curr.type == TOK_IDENT && peek(p).type == TOK_IDENT && !find_var(p, p->curr.name, p->curr.len)) {
    parse_type(p);
  }

  struct node_t* lhs = parse_expr(p);
  enum token_type_t op = p->curr.type;

  if (op == TOK_ASSIGN || op == TOK_INC || op == TOK_DEC ||
      (op >= TOK_PLUS_ASSIGN && op <= TOK_BXOR_ASSIGN)) {
    if (lhs->type == NODE_ADDR && lhs->left->ty->kind == TY_ARRAY) fail("cannot assign to an array, assign its elements");
    if (!is_lvalue(lhs)) fail("cannot assign to this");
    struct node_t* value = parse_assign_value(p, lhs);
    check_assign(lhs->ty, value);
    return new_bin(lhs, value, NODE_ASSIGN);
  }

  if (lhs->type == NODE_CALL || lhs->type == NODE_CALLPTR) return lhs;

  if (is_lvalue(lhs)) fail("expected ':='");
  fail("expected a statement");
  return NULL;
}

static struct node_t* parse_stmt_list(struct parser_t* p, enum token_type_t stop) {
  struct node_t* head = NULL;
  struct node_t* tail = NULL;

  while (p->curr.type != stop) {
    if (p->curr.type == TOK_EOF) fail("expected '}'");

    struct node_t* s = parse_stmt(p);
    if (!s) continue;

    if (!head) head = s;
    else tail->next = s;
    tail = s;
  }

  return head;
}

static struct node_t* parse_stmt(struct parser_t* p) {

  if (p->curr.type == TOK_SEMI) {
    advance(p);
    return NULL;
  }

  if (p->curr.type == TOK_PRINT) {
      advance(p);
      expect(p,TOK_LPAREN,"expected '('");
      struct node_t* v = parse_expr(p);
      check_scalar(v);
      expect(p,TOK_RPAREN,"expected ')'");
      expect(p,TOK_SEMI,"expected ';'");
      return new_bin(v,NULL,NODE_PRINT);
  }

  if (p->curr.type == TOK_LBRACE) {
    advance(p);
    p->depth++;
    struct node_t* body = parse_stmt_list(p,TOK_RBRACE);
    scope_exit(p);
    p->depth--;
    expect(p,TOK_RBRACE,"'}'");
    return new_bin(body,NULL,NODE_BLOCK);
  }

  if (p->curr.type == TOK_IF) {
    advance(p);
    expect(p,TOK_LPAREN,"expected '(' after if");
    struct node_t* cond = parse_expr(p);
    check_scalar(cond);
    expect(p,TOK_RPAREN,"expected ')' after if");
    struct node_t* stmt = parse_stmt(p);
    struct node_t* els  = NULL;

    if (p->curr.type == TOK_ELSE) {
      advance(p);
      els = parse_stmt(p);
    }

    struct node_t* n = calloc(1, sizeof(struct node_t));
    n->type = NODE_IF;
    n->cond = cond;
    n->then = stmt ? stmt : new_bin(NULL, NULL, NODE_BLOCK);
    n->els  = els;
    return n;
  }

  if (p->curr.type == TOK_DEFER) {   // defer free(p);  runs when the block ends, last one first
    advance(p);

    if (is_type_start(p)) 
      fail("declare variables before the defer, not inside it");

    int saved_in = p->in_defer, saved_base = p->defer_loop_base;
    p->in_defer = 1;
    p->defer_loop_base = p->loop_depth;

    struct node_t* body = parse_stmt(p);
    p->in_defer = saved_in;
    p->defer_loop_base = saved_base;

    if (!body) fail("defer needs a statement, e.g. defer free(p);");
    return new_bin(body, NULL, NODE_DEFER);
  }

  if (p->curr.type == TOK_RET) {
    if (p->in_defer) fail("cannot return from inside a defer");
    advance(p);
    if (p->curr.type == TOK_SEMI) {
      if (p->cur_ret->kind != TY_VOID) fail("this function must return a value");
      advance(p);
      return new_bin(NULL,NULL,NODE_RET);
    }
    if (p->cur_ret->kind == TY_VOID) fail("a void function cannot return a value");
    struct node_t* val = parse_expr(p);
    expect(p,TOK_SEMI,"expected ';'");
    check_assign(p->cur_ret, val);
    return new_bin(val,NULL,NODE_RET);
  }

  if (p->curr.type == TOK_WHL) {
    advance(p);
    expect(p,TOK_LPAREN,"expected '(' after while");
    struct node_t* cond = parse_expr(p);
    check_scalar(cond);
    expect(p,TOK_RPAREN,"expected ')' after while");
    p->loop_depth++;
    struct node_t* stmt = parse_stmt(p);
    p->loop_depth--;

    struct node_t* n = calloc(1, sizeof(struct node_t));
    n->type = NODE_WHL;
    n->wcond = cond;
    n->stmts = stmt ? stmt : new_bin(NULL, NULL, NODE_BLOCK);
    return n;
  }

  if (p->curr.type == TOK_FOR) {
    advance(p);
    expect(p,TOK_LPAREN,"expected '(' after for");
    p->depth++;

    struct node_t* n = calloc(1, sizeof(struct node_t));
    n->type = NODE_FOR;

    if (p->curr.type != TOK_SEMI) n->finit = parse_simple(p);
    expect(p,TOK_SEMI,"expected ';' in for");
    if (p->curr.type != TOK_SEMI) { n->fcond = parse_expr(p); check_scalar(n->fcond); }
    expect(p,TOK_SEMI,"expected ';' in for");
    if (p->curr.type != TOK_RPAREN) n->fstep = parse_simple(p);
    expect(p,TOK_RPAREN,"expected ')' after for");

    p->loop_depth++;
    struct node_t* body = parse_stmt(p);
    p->loop_depth--;
    n->fbody = body ? body : new_bin(NULL, NULL, NODE_BLOCK);

    scope_exit(p);
    p->depth--;
    return n;
  }

  if (p->curr.type == TOK_BREAK || p->curr.type == TOK_CONTINUE) {
    enum node_type_t t = p->curr.type == TOK_BREAK ? NODE_BREAK : NODE_CONTINUE;
    if (p->loop_depth == 0) fail("break/continue outside of a loop");
    if (p->in_defer && p->loop_depth <= p->defer_loop_base) fail("cannot break or continue out of a defer");
    advance(p);
    expect(p,TOK_SEMI,"expected ';'");
    return new_bin(NULL, NULL, t);
  }

  struct node_t* s = parse_simple(p);
  expect(p,TOK_SEMI,"expected ';'");
  return s;
}

//==== top level =====================================================================

// does this statement contain a break that leaves the loop it is in (not an inner one)?
// (expressions count too: i32* q := p ?? break; leaves the loop when p is null)
static int has_break(struct node_t* s) {
  if (!s) return 0;
  switch (s->type) {
    case NODE_BREAK: return 1;
    case NODE_WHL: case NODE_FOR: return 0;   // loops: their breaks are their own
    case NODE_DEFER: case NODE_FUNC: case NODE_CONTINUE: return 0;
    case NODE_NUM: case NODE_FNUM: case NODE_VAR: case NODE_GVAR: case NODE_STR: case NODE_FUNCREF: return 0;
    case NODE_BLOCK: for (struct node_t* c = s->left; c; c = c->next) if (has_break(c)) return 1; return 0;
    case NODE_IF: case NODE_COALESCE: return has_break(s->cond) || has_break(s->then) || has_break(s->els);
    case NODE_CALL: for (struct node_t* a = s->args; a; a = a->next) if (has_break(a)) return 1; return 0;
    case NODE_CALLPTR:
      if (has_break(s->callee)) return 1;
      for (struct node_t* a = s->args; a; a = a->next) if (has_break(a)) return 1;
      return 0;
    case NODE_MEMBER: return has_break(s->mbase);
    default: return has_break(s->left) || has_break(s->right);   // operators, assignments, return, casts
  }
}

// does running this statement always end in a return (or loop forever)?
static int always_returns(struct node_t* s) {
  if (!s) return 0;
  switch (s->type) {
    case NODE_RET: return 1;
    case NODE_BLOCK: {
      for (struct node_t* c = s->left; c; c = c->next) if (always_returns(c)) return 1;
      return 0;
    }
    case NODE_IF: return s->els && always_returns(s->then) && always_returns(s->els);
    case NODE_FOR: return (!s->fcond || (s->fcond->type == NODE_NUM && s->fcond->num_val != 0)) && !has_break(s->fbody);   // for (;;) and for (;true;)
    case NODE_WHL: return s->wcond->type == NODE_NUM && s->wcond->num_val != 0 && !has_break(s->stmts);                      // while (1) and while (true)
    case NODE_CALL: return name_eq(s->cname, s->clen, "exit", 4) || name_eq(s->cname, s->clen, "abort", 5);
    default: return 0;
  }
}

static void add_function(struct parser_t* p, struct node_t* fn) {
  if (!p->prog_head) p->prog_head = fn;
  else p->prog_tail->next = fn;
  p->prog_tail = fn;
}

static void parse_func_rest(struct parser_t* p, const char* tname , int tlen, struct type_t* ret, int is_extern) {

  if (ret->kind != TY_VOID) check_object_type(ret);
  if (ret->kind == TY_STRUCT) fail("functions cannot return a struct, return a pointer");

  expect(p, TOK_LPAREN, "expected '('");
  p->nvars = 0;
  p->depth = 1;
  int nparams = 0;
  int variadic = 0;
  struct type_t* ptypes[32];

  if (p->curr.type != TOK_RPAREN) {
    for (;;) {
      if (p->curr.type == TOK_ELLIPSIS) {
        if (!is_extern) fail("'...' is only allowed on extern functions");
        advance(p);
        variadic = 1;
        break;
      }
      struct type_t* ty = parse_type(p);
      if (ty->kind == TY_VOID && nparams == 0 && p->curr.type == TOK_RPAREN) break;   // f(void)
      check_object_type(ty);

            if (ty->kind == TY_STRUCT && is_extern) fail("pass structs by pointer to extern functions, or import the C header instead"); // only extern fns fails now (self note for the future: refatoring ts will be a nightmare)
      if (nparams == 32) fail("too many params (max 32)");

      ptypes[nparams] = ty;
      if (p->curr.type == TOK_IDENT) {
        declare_var(p, p->curr.name, p->curr.len, ty);   // the PARAMETER's name
        advance(p);                                  // consume it
      } else if (!is_extern && p->curr.type != TOK_RPAREN && p->curr.type != TOK_COMMA) {
        fail_name(p, "a parameter name");
      } else {
        declare_var(p, "", 0, ty);
        p->vars[p->nvars - 1].dead = 1;
      }
      nparams++;
      if (p->curr.type == TOK_COMMA) { advance(p); continue; }
      break;
    }
  }

  expect(p, TOK_RPAREN, "expected ')'");
  p->depth = 0;

  struct func_t* f = find_func(p, tname, tlen);
  if (f) {
    int same = f->nparams == nparams && f->variadic == variadic && same_type(f->ret, ret);
    for (int i = 0; same && i < nparams; i++) same = same_type(f->params[i], ptypes[i]);
    if (!same) {
      report("conflicting declaration of '%.*s'\n", tlen, tname);
    }
  } else {
    if (find_global(p, tname, tlen)) fail("a global already has this name");
    if (p->nfuncs == MAX_FUNCS) fail("too many functions");
    f = &p->funcs[p->nfuncs++];
    memset(f, 0, sizeof(*f));
    f->pos = tname - err_src;
    f->end = f->pos + tlen;
    f->src = err_src;
    f->file = err_file;
    f->name = tname;
    f->len = tlen;
    f->ret = ret;
    f->nparams = nparams;
    f->variadic = variadic;
    for (int i = 0; i < nparams; i++) f->params[i] = ptypes[i];
  }
  if (is_extern) f->is_extern = 1;

  // a prototype or an extern: no body
  if (p->curr.type == TOK_SEMI) {
    advance(p);
    return;
  }
  if (is_extern) fail("extern functions have no body, end them with ';'");

  if (f->defined) {
    report("redefined function '%.*s'\n", tlen, tname);
  }
  f->defined = 1;
  p->cur_ret = ret;
  p->loop_depth = 0;

  if (p->curr.type != TOK_LBRACE) {
    report("expected '{'\n");
  }
  struct node_t* bdy = parse_stmt(p);

  if (ret->kind != TY_VOID && !name_eq(tname, tlen, "main", 4) && !always_returns(bdy)) {
    char* rn = type_name(ret);
    report_at(p->prev_end - 1, p->prev_end, fmt_msg("add 'return ...;' before this '}' (it must return a '%s' on every path)", rn),
              "function '%.*s' can reach its end without returning a value", tlen, tname);
  }

  struct node_t* fn = calloc(1,sizeof(struct node_t));
  fn->type = NODE_FUNC;
  fn->funblock = bdy;
  fn->fname = tname;
  fn->flen = tlen;
  fn->nlocal = p->nvars;
  fn->nparam = nparams;
  fn->fret = ret;
  fn->lvars = malloc(sizeof(struct var_t) * (p->nvars ? p->nvars : 1));
  memcpy(fn->lvars, p->vars, sizeof(struct var_t) * p->nvars);
  add_function(p, fn);
}

static void add_named_type(struct parser_t* p, const char* name, int len, struct type_t* ty) {
  if (find_named_type(p, name, len)) fail("this type name is already used");
  if (p->ntypes == MAX_TYPES) fail("too many types");
  p->types[p->ntypes].name = name;
  p->types[p->ntypes].len = len;
  p->types[p->ntypes].ty = ty;
  p->ntypes++;
}

// struct Name { T a; T b[4]; }
static void parse_struct(struct parser_t* p) {
  advance(p);
  if (p->curr.type != TOK_IDENT) fail_name(p, "a struct name");

  struct type_t* st = calloc(1, sizeof(struct type_t));
  st->kind = TY_STRUCT;
  st->name = p->curr.name;
  st->name_len = p->curr.len;
  st->align = 1;
  add_named_type(p, p->curr.name, p->curr.len, st);   // registered first, so 'Name* next' works inside
  advance(p);
  expect(p, TOK_LBRACE, "expected '{' after the struct name");

  int cap = 8;
  st->fields = malloc(sizeof(struct field_t) * cap);
  int offset = 0;

  while (p->curr.type != TOK_RBRACE) {
    if (p->curr.type == TOK_EOF) fail("expected '}'");
    struct type_t* ft = parse_type(p);
    if (ft->kind == TY_PTR && ft->nonnull) {
      char* n = type_name(ft);
      report_help(fmt_msg("use '%.*s*' for fields; '!' is for locals, parameters and return types", (int)strlen(n) - 1, n), "a struct field cannot be '%s'", n);
    }
    if (p->curr.type != TOK_IDENT) fail_name(p, "a field name");
    const char* fname = p->curr.name;
    int flen = p->curr.len;
    advance(p);
    ft = parse_array_suffix(p, ft);
    check_object_type(ft);
    expect(p, TOK_SEMI, "expected ';' after a field");

    for (int i = 0; i < st->nfields; i++) {
      if (name_eq(st->fields[i].name, st->fields[i].len, fname, flen)) fail("duplicate field name");
    }
    if (st->nfields == cap) { cap *= 2; st->fields = realloc(st->fields, sizeof(struct field_t) * cap); }

    offset = align_up(offset, ft->align);
    struct field_t* f = &st->fields[st->nfields++];
    memset(f, 0, sizeof *f);
    f->name = fname;
    f->len = flen;
    f->ty = ft;
    f->offset = offset;
    offset += ft->size;
    if (ft->align > st->align) st->align = ft->align;
  }
  advance(p);
  if (p->curr.type == TOK_SEMI) advance(p);

  st->size = align_up(offset, st->align);
  st->complete = 1;
}

// const T NAME := value;   a name for a value known while compiling
static void parse_const(struct parser_t* p) {
  advance(p);
  struct type_t* ty = parse_type(p);
  if (ty->kind != TY_INT && ty->kind != TY_FLOAT) fail("a const holds a number or a bool");
  if (p->curr.type != TOK_IDENT) fail_name(p, "a const name");
  const char* name = p->curr.name;
  int len = p->curr.len;
  if (find_const(p, name, len) || find_global(p, name, len) || find_func(p, name, len)) {
    report("'%.*s' is already used, pick another name", len, name);
  }
  advance(p);
  expect(p, TOK_ASSIGN, "expected ':=' after the const name");
  struct node_t* v = parse_expr(p);
  check_assign(ty, v);
  if (v->type != NODE_NUM && v->type != NODE_FNUM) {
    report_at(v->pos, v->end, "use numbers and other consts only; variables and calls only exist when the program runs",
              "a const's value must be known while compiling");
  }
  expect(p, TOK_SEMI, "expected ';'");
  if (p->nconsts == MAX_CONSTS) fail("too many consts");
  struct const_t* c = &p->consts[p->nconsts++];
  memset(c, 0, sizeof(*c));
  c->name = name;
  c->len = len;
  if (ty->kind == TY_FLOAT) {
    c->is_float = 1;
    c->fval = v->type == NODE_FNUM ? v->fnum : (double)v->num_val;
  } else {
    c->val = v->num_val;
    c->is_bool = ty == ty_bool;
    c->big = v->big || (ty == ty_u64 && v->num_val < 0);
  }
}

// enum Name { A, B = 5, C }
static void parse_enum(struct parser_t* p) {
  advance(p);
  if (p->curr.type != TOK_IDENT) fail_name(p, "an enum name");
  add_named_type(p, p->curr.name, p->curr.len, ty_i32);
  advance(p);
  expect(p, TOK_LBRACE, "expected '{' after the enum name");

  long long next = 0;
  while (p->curr.type != TOK_RBRACE) {
    if (p->curr.type != TOK_IDENT) fail_name(p, "an enum value name");
    const char* name = p->curr.name;
    int len = p->curr.len;
    advance(p);
    if (p->curr.type == TOK_ASSIGN) {
      advance(p);
      int sign = 1;
      if (p->curr.type == TOK_MINUS) { sign = -1; advance(p); }
      if (p->curr.type != TOK_NUMBER) fail("enum values must be numbers");
      if (p->curr.big) fail("enum values must fit in i32");
      next = sign * p->curr.num_val;
      advance(p);
    }
    if (find_const(p, name, len)) fail("duplicate enum value name");
    if (p->nconsts == MAX_CONSTS) fail("too many enum values");
    check_lit(next, ty_i32);
    p->consts[p->nconsts].name = name;
    p->consts[p->nconsts].len = len;
    p->consts[p->nconsts].val = next;
    p->nconsts++;
    next++;
    if (p->curr.type == TOK_COMMA) { advance(p); continue; }
    if (p->curr.type != TOK_RBRACE) fail("expected ',' or '}' in enum");
  }
  advance(p);
  if (p->curr.type == TOK_SEMI) advance(p);
}

char* read_file(const char* path);
static void parse_file(struct parser_t* p, const char* path, char* src);

// import "file.nc";   paths are relative to the importing file
static const char* exe_dir = ".";   // folder of the nullc program itself (set in main)

static int is_abs_path(const char* s) {
#ifdef _WIN32
  if (s[0] && s[1] == ':') return 1;
  if (s[0] == '\\') return 1;
#endif
  return s[0] == '/';
}

static int file_exists(const char* path) {
  FILE* f = fopen(path, "rb");
  if (!f) return 0;
  fclose(f);
  return 1;
}

static int last_slash(const char* s) {
  int i = -1;
  for (int k = 0; s[k]; k++) if (s[k] == '/' || s[k] == '\\') i = k;
  return i;
}

// where an import can live, in order:
//   1. next to the importing file
//   2. each folder in NULLC_PATH (':' separated; ';' on Windows)
//   3. next to nullc, in lib/ next to nullc, and in ../lib/nullc (an installed nullc)
static int resolve_import(struct parser_t* p, const char* rel, char* out, int cap, char* tried, int tcap) {
  tried[0] = '\0';
  if (is_abs_path(rel)) {
    snprintf(out, cap, "%s", rel);
    snprintf(tried, tcap, "%s", rel);
    return file_exists(out);
  }

  int slash = last_slash(p->cur_path);
  snprintf(out, cap, "%.*s%s", slash + 1, p->cur_path, rel);
  snprintf(tried, tcap, "%s", out);
  if (file_exists(out)) return 1;

  const char* env = getenv("NULLC_PATH");
#ifdef _WIN32
  char sep = ';';
#else
  char sep = ':';
#endif
  while (env && *env) {
    const char* e = strchr(env, sep);
    int n = e ? (int)(e - env) : (int)strlen(env);
    if (n > 0) {
      snprintf(out, cap, "%.*s/%s", n, env, rel);
      size_t tl = strlen(tried);
      snprintf(tried + tl, tcap - tl, ", %s", out);
      if (file_exists(out)) return 1;
    }
    env = e ? e + 1 : NULL;
  }

  const char* sub[] = { "", "lib/", "../lib/nullc/" };
  for (int i = 0; i < 3; i++) {
    snprintf(out, cap, "%s/%s%s", exe_dir, sub[i], rel);
    size_t tl = strlen(tried);
    snprintf(tried + tl, tcap - tl, ", %s", out);
    if (file_exists(out)) return 1;
  }
  return 0;
}

static void import_c_header(struct parser_t* p, const char* header, int spos, int send);

// the one true spelling of a path, so a file is never read twice under two names
static const char* canon_path(const char* path) {
  char real[4096];
#ifdef _WIN32
  if (_fullpath(real, path, sizeof real)) return strdup(real);
#else
  if (realpath(path, real)) return strdup(real);
#endif
  return strdup(path);
}

static void parse_import(struct parser_t* p) {
  advance(p);
  if (p->curr.type != TOK_STRING) fail("expected a file name string after import");

  char path[4096];
  char tried[8192];
  const char* rel = p->curr.name;
  int spos = p->curr.pos, send = p->curr.end;
  advance(p);
  expect(p, TOK_SEMI, "expected ';' after import");

  size_t rl = strlen(rel);
  if (rl > 2 && strcmp(rel + rl - 2, ".h") == 0) {   // a C header
    for (int i = 0; i < p->nimports; i++) if (strcmp(p->imports[i], rel) == 0) return;
    if (p->nimports == MAX_IMPORTS) fail("too many imports");
    p->imports[p->nimports++] = strdup(rel);
    import_c_header(p, rel, spos, send);
    return;
  }

  int found = resolve_import(p, rel, path, sizeof path, tried, sizeof tried);

  const char* key = found ? canon_path(path) : strdup(path);
  for (int i = 0; i < p->nimports; i++) {
    if (p->import_keys[i] && strcmp(p->import_keys[i], key) == 0) return;   // each file once, however it's spelled
  }
  if (p->nimports == MAX_IMPORTS) fail("too many imports");
  p->import_keys[p->nimports] = key;
  p->imports[p->nimports++] = strdup(path);

  char* src = found ? read_file(path) : NULL;
  if (!src) report_at(spos, send, fmt_msg("looked in: %s", tried), "cannot find '%s'", rel);

  struct lexer_t saved_lx = p->lx;
  struct token_t saved_tok = p->curr;
  const char* saved_path = p->cur_path;
  const char* saved_file = err_file;
  const char* saved_src = err_src;
  int saved_prev = p->prev_end;

  parse_file(p, p->imports[p->nimports - 1], src);

  p->lx = saved_lx;
  p->curr = saved_tok;
  p->cur_path = saved_path;
  p->prev_end = saved_prev;
  err_file = saved_file;
  err_src = saved_src;
  err_line = p->curr.line;
  err_pos = p->curr.pos;
  err_end = p->curr.end;
}

static void parse_top_lvl(struct parser_t* p) {
  if (p->curr.type == TOK_IMPORT)   { parse_import(p); return; }
  if (p->curr.type == TOK_STRUCT)   { parse_struct(p); return; }
  if (p->curr.type == TOK_ENUM)     { parse_enum(p);   return; }
    if (p->curr.type == TOK_CONST)  { parse_const(p);  return; }

  int is_extern = 0;
  if (p->curr.type == TOK_EXTERN) { is_extern = 1; advance(p); }

  if (!is_type_start(p) && p->curr.type != TOK_IDENT) {
    report_help("statements go inside a function, like: int main() { ... }", "expected a type, found %s", found_text(p));
  }
  struct type_t* ty = parse_type(p);

  if (p->curr.type != TOK_IDENT) {
    fail_name(p, "a function or variable name");
  }

  const char* tname = p->curr.name;
  int tlen = p->curr.len;
  advance(p);

  // means a function
  if (p->curr.type == TOK_LPAREN) {
    parse_func_rest(p,tname,tlen,ty,is_extern);
    return;
  }
  if (is_extern) fail("only functions can be extern");
  if (ty->kind == TY_PTR && ty->nonnull) {
    char* n = type_name(ty);
    report_help(fmt_msg("use '%.*s*' for globals; '!' is for locals, parameters and return types", (int)strlen(n) - 1, n), "a global cannot be '%s'", n);
  }

  int name_pos = p->prev_end - tlen;
  int open = 0;
  ty = parse_decl_array_suffix(p, ty, &open);
  check_object_type(ty);

  if (p->curr.type != TOK_ASSIGN && p->curr.type != TOK_SEMI) {
    report("parse error: expected '(' or ';' after '%.*s'\n", tlen, tname);
  }

  // an array with values: { 1, 2, 3 } or "text"
  if (p->curr.type == TOK_ASSIGN && ty->kind == TY_ARRAY) {
    advance(p);
    if (p->curr.type != TOK_LBRACE && p->curr.type != TOK_STRING) {
      report("an array needs a list of values in braces, e.g. { 1, 2, 3 }, found %s", found_text(p));
    }
    struct init_t* list = parse_init(p);
    if (open) ty = array_of(ty->base, init_length(list, ty));
    struct var_t* g = declare_global(p, tname, tlen, ty);
    g->ainit = calloc(scalar_count(ty), sizeof(struct node_t*));
    walk_init(list, ty, 0, global_init_leaf, g->ainit);
    expect(p,TOK_SEMI,"expected ';'");
    return;
  }
  if (open) {
    report_at(name_pos, name_pos + tlen, "give it a size, i32 a[10];, or values, i32 a[] := {1, 2, 3};", "'%.*s[]' needs values to work out its length", tlen, tname);
  }

  struct var_t* g = declare_global(p, tname, tlen, ty);

  // global var
  if (p->curr.type == TOK_ASSIGN) {
    advance(p);

    if (p->curr.type == TOK_STRING) {
      if (ty->kind != TY_PTR || ty->base->kind != TY_INT || ty->base->size != 1) fail("a string needs a u8* variable");
      g->init_str = p->curr.name;
      g->init_strlen = p->curr.len;
      advance(p);
    } else {
      if (ty->kind != TY_INT && ty->kind != TY_PTR && ty->kind != TY_FLOAT) fail("only numbers and pointers can have an initializer");
      if (p->curr.type == TOK_TRUE || p->curr.type == TOK_FALSE) {
        if (ty != ty_bool) report_help("true and false only go in a 'bool'", "type mismatch: expected '%s', found 'bool'", type_name(ty));
        g->init = p->curr.type == TOK_TRUE;
        advance(p);
        expect(p,TOK_SEMI,"expected ';'");
        return;
      }
      if (p->curr.type == TOK_NULL) {
        if (ty->kind != TY_PTR) report_help("null only goes in a pointer", "type mismatch: expected '%s', found 'void*'", type_name(ty));
        g->init = 0;
        advance(p);
        expect(p,TOK_SEMI,"expected ';'");
        return;
      }
      if (is_fnptr(ty) && p->curr.type == TOK_IDENT && find_func(p, p->curr.name, p->curr.len)) {   // fn i32(i32) f := twice;
        struct node_t* e = parse_or(p);
        if (e->type != NODE_FUNCREF) fail("global initializer must be a constant");
        check_assign(ty, e);
        g->init_fn = fmt_msg("%.*s", e->glen, e->gname);
        expect(p,TOK_SEMI,"expected ';'");
        return;
      }
      // any constant expression: 42, -1, WIDTH * 2, (1 << 10) - 1, 2.5 / 4.0
      struct node_t* v = parse_expr(p);
      if (v->type != NODE_NUM && v->type != NODE_FNUM) {
        report_at(v->pos, v->end, "use numbers and consts only; set it inside main if it needs variables or calls",
                  "a global's value must be known while compiling");
      }
      if (ty->kind == TY_FLOAT) g->finit = v->type == NODE_FNUM ? v->fnum : (double)v->num_val;
      else {
        if (v->type == NODE_FNUM) report_at(v->pos, v->end, "cast it inside a function, or make this a float", "type mismatch: expected '%s', found a float", type_name(ty));
        check_assign(ty, v);
        g->init = v->num_val;
      }
    }
  }
  expect(p,TOK_SEMI,"expected ';'");
}

static void check_undefined(struct parser_t* p) {
  for (int i = 0; i < p->nfuncs; i++) {
    struct func_t* f = &p->funcs[i];
    if (f->used && !f->defined && !f->is_extern) {
      err_src = f->src;
      err_file = f->file;
      report_at(f->pos, f->end, "define it somewhere, or mark it 'extern' if it comes from C",
                "function '%.*s' is declared and called but never defined", f->len, f->name);
    }
  }
}

static void parse_file(struct parser_t* p, const char* path, char* src) {
  p->lx.src = src;
  err_src = src;
  p->lx.curr_pos = 0;
  p->lx.line = 1;
  p->cur_path = path;
  err_file = path;
  advance(p);

  while (p->curr.type != TOK_EOF) {
    parse_top_lvl(p);
  }
}

//==============================================================================================================//
//===============================================   C HEADERS    ===============================================//
//==============================================================================================================//
// import "math.h";  asks clang to read the header and describe it as JSON (its syntax tree),
// then turns each C function, struct, enum, typedef, extern variable and simple #define into nullC.

static int run_command(const char* cmd);
static void append_arg(char* cmd, size_t cap, const char* arg);

//==== a small JSON reader ==============================================================

enum { J_NULL, J_BOOL, J_NUM, J_STR, J_ARR, J_OBJ };

struct json_t {
  int type;
  int boolean;
  double num;
  char* str;
  int n;
  char** keys;
  struct json_t** items;
};

struct jreader_t {
  const char* s;
  size_t pos;
  size_t len;
};

static struct json_t* json_value(struct jreader_t* r);

static void json_ws(struct jreader_t* r) {
  while (r->pos < r->len && (r->s[r->pos] == ' ' || r->s[r->pos] == '\n' || r->s[r->pos] == '\r' || r->s[r->pos] == '\t')) r->pos++;
}

static char* json_string(struct jreader_t* r) {
  r->pos++;   // opening quote
  size_t cap = 16, n = 0;
  char* out = malloc(cap);
  while (r->pos < r->len && r->s[r->pos] != '"') {
    char c = r->s[r->pos++];
    if (c == '\\' && r->pos < r->len) {
      char e = r->s[r->pos++];
      switch (e) {
        case 'n': c = '\n'; break;
        case 't': c = '\t'; break;
        case 'r': c = '\r'; break;
        case 'b': c = '\b'; break;
        case 'f': c = '\f'; break;
        case 'u': c = '?'; r->pos += 4; break;
        default: c = e; break;
      }
    }
    if (n + 1 >= cap) { cap *= 2; out = realloc(out, cap); }
    out[n++] = c;
  }
  r->pos++;   // closing quote
  out[n] = '\0';
  return out;
}

static struct json_t* json_value(struct jreader_t* r) {
  json_ws(r);
  struct json_t* v = calloc(1, sizeof(struct json_t));
  if (r->pos >= r->len) return v;
  char c = r->s[r->pos];
  if (c == '{' || c == '[') {
    int obj = c == '{';
    v->type = obj ? J_OBJ : J_ARR;
    r->pos++;
    int cap = 4;
    v->items = malloc(sizeof(struct json_t*) * cap);
    if (obj) v->keys = malloc(sizeof(char*) * cap);
    for (;;) {
      json_ws(r);
      if (r->pos >= r->len) break;
      if (r->s[r->pos] == (obj ? '}' : ']')) { r->pos++; break; }
      if (r->s[r->pos] == ',') { r->pos++; continue; }
      if (v->n == cap) {
        cap *= 2;
        v->items = realloc(v->items, sizeof(struct json_t*) * cap);
        if (obj) v->keys = realloc(v->keys, sizeof(char*) * cap);
      }
      if (obj) {
        v->keys[v->n] = json_string(r);
        json_ws(r);
        r->pos++;   // ':'
      }
      v->items[v->n++] = json_value(r);
    }
    return v;
  }
  if (c == '"') { v->type = J_STR; v->str = json_string(r); return v; }
  if (c == 't') { v->type = J_BOOL; v->boolean = 1; r->pos += 4; return v; }
  if (c == 'f') { v->type = J_BOOL; r->pos += 5; return v; }
  if (c == 'n') { v->type = J_NULL; r->pos += 4; return v; }
  v->type = J_NUM;
  char* end;
  v->num = strtod(r->s + r->pos, &end);
  if (end == r->s + r->pos) { v->type = J_NULL; r->pos++; return v; }   // not JSON here: skip it, never loop
  r->pos = end - r->s;
  return v;
}

static struct json_t* jget(struct json_t* o, const char* key) {
  if (!o || o->type != J_OBJ) return NULL;
  for (int i = 0; i < o->n; i++) if (strcmp(o->keys[i], key) == 0) return o->items[i];
  return NULL;
}

static const char* jstr(struct json_t* o, const char* key) {
  struct json_t* v = jget(o, key);
  return v && v->type == J_STR ? v->str : NULL;
}

static int jtrue(struct json_t* o, const char* key) {
  struct json_t* v = jget(o, key);
  return v && v->type == J_BOOL && v->boolean;
}

//==== C types to nullC types ===========================================================
// added this when i was sleepy check it later

struct cmap_t {
  const char* name;     // a C typedef name or "struct X"
  struct type_t* ty;    // NULL = known but can't be used by value (opaque)
};

static struct cmap_t* cmap;
static int ncmap, capcmap;
static int* cmap_slot;          
static int cmap_cap;

static void cmap_put(int i) {
  unsigned h = name_hash(cmap[i].name, (int)strlen(cmap[i].name)) & (unsigned)(cmap_cap - 1);
  while (cmap_slot[h] && strcmp(cmap[cmap_slot[h] - 1].name, cmap[i].name) != 0) h = (h + 1) & (unsigned)(cmap_cap - 1);
  cmap_slot[h] = i + 1;   
}

static void cmap_add(const char* name, struct type_t* ty) {
  if (ncmap == capcmap) {
    capcmap = capcmap ? capcmap * 2 : 256;
    cmap = realloc(cmap, sizeof(struct cmap_t) * capcmap);
  }
  cmap[ncmap].name = strdup(name);
  cmap[ncmap].ty = ty;
  ncmap++;
  if (2 * ncmap > cmap_cap) {   // grow the hash table and re-add everything, oldest first
    free(cmap_slot);
    cmap_cap = cmap_cap ? cmap_cap * 2 : 1024;
    cmap_slot = calloc((size_t)cmap_cap, sizeof(int));
    for (int i = 0; i < ncmap; i++) cmap_put(i);
  } else cmap_put(ncmap - 1);
}

static struct cmap_t* cmap_find(const char* name) {
  if (!cmap_cap) return NULL;
  unsigned h = name_hash(name, (int)strlen(name)) & (unsigned)(cmap_cap - 1);
  while (cmap_slot[h]) {
    if (strcmp(cmap[cmap_slot[h] - 1].name, name) == 0) return &cmap[cmap_slot[h] - 1];
    h = (h + 1) & (unsigned)(cmap_cap - 1);
  }
  return NULL;
}

static struct type_t ty_opaque_ = { .kind = TY_VOID, .size = 0, .align = 1, .complete = 0 };
static struct type_t* ty_opaque = &ty_opaque_;   // something we can only point at

// remove words that don't change the type's layout
static void ctype_clean(const char* in, char* out, int cap) {
  static const char* drop[] = { "const", "volatile", "restrict", "__restrict", "_Nonnull", "_Nullable",
                                "_Null_unspecified", "__unaligned", "_Atomic", NULL };
  int n = 0;
  const char* s = in;
  while (*s && n < cap - 1) {
    if (my_isalpha(*s)) {
      const char* w = s;
      while (my_isalnum(*s)) s++;
      int wl = (int)(s - w);
      int skip = 0;
      for (int i = 0; drop[i]; i++) if ((int)strlen(drop[i]) == wl && strncmp(w, drop[i], wl) == 0) skip = 1;
      if (!skip) {
        if (n > 0 && out[n - 1] != ' ' && my_isalnum(out[n - 1])) out[n++] = ' ';
        for (int i = 0; i < wl && n < cap - 1; i++) out[n++] = w[i];
        out[n++] = ' ';
      }
      continue;
    }
    if (*s == ' ') { s++; continue; }
    out[n++] = *s++;
  }
  while (n > 0 && out[n - 1] == ' ') n--;
  out[n] = '\0';
}

static struct type_t* c_builtin(const char* b) {
  static const struct { const char* c; int kind; int size; int sign; } tab[] = {
    {"char", TY_INT, 1, 0}, {"signed char", TY_INT, 1, 1}, {"unsigned char", TY_INT, 1, 0},
    {"short", TY_INT, 2, 1}, {"short int", TY_INT, 2, 1}, {"signed short", TY_INT, 2, 1},
    {"unsigned short", TY_INT, 2, 0}, {"unsigned short int", TY_INT, 2, 0},
    {"int", TY_INT, 4, 1}, {"signed", TY_INT, 4, 1}, {"signed int", TY_INT, 4, 1},
    {"unsigned", TY_INT, 4, 0}, {"unsigned int", TY_INT, 4, 0},
    {"long", TY_INT, (int)sizeof(long), 1}, {"long int", TY_INT, (int)sizeof(long), 1},
    {"signed long", TY_INT, (int)sizeof(long), 1},
    {"unsigned long", TY_INT, (int)sizeof(long), 0}, {"unsigned long int", TY_INT, (int)sizeof(long), 0},
    {"long long", TY_INT, 8, 1}, {"long long int", TY_INT, 8, 1}, {"signed long long", TY_INT, 8, 1},
    {"unsigned long long", TY_INT, 8, 0}, {"unsigned long long int", TY_INT, 8, 0},
    {"float", TY_FLOAT, 4, 1}, {"double", TY_FLOAT, 8, 1},
    {"_Bool", TY_INT, 1, -1}, {"bool", TY_INT, 1, -1}, {"void", TY_VOID, 0, 0},
    {NULL, 0, 0, 0}
  };
  for (int i = 0; tab[i].c; i++) {
    if (strcmp(tab[i].c, b) != 0) continue;
    if (tab[i].kind == TY_VOID) return ty_void;
    if (tab[i].sign == -1) return ty_bool;
    if (tab[i].kind == TY_FLOAT) return tab[i].size == 4 ? ty_f32 : ty_f64;
    switch (tab[i].size * 2 + tab[i].sign) {
      case 2: return ty_u8;  case 3: return ty_i8;
      case 4: return ty_u16; case 5: return ty_i16;
      case 8: return ty_u32; case 9: return ty_i32;
      case 16: return ty_u64; case 17: return ty_i64;
    }
  }
  return NULL;
}

// a C type, as clang spells it, to a nullC type; NULL if nullC can't express it
static struct type_t* c_type(const char* spelled);

// "int (*)(const void *, const void *)" -> fn i32(void*, void*), or NULL
static struct type_t* c_fn_type(const char* t) {
  // the outermost (*), or (**) for a pointer to one: the first at bracket depth 0
  int depth = 0, star = -1, nstars = 0, n = (int)strlen(t);
  for (int i = 0; i + 2 < n; i++) {
    if (depth == 0 && t[i] == '(' && t[i + 1] == '*') {
      int k = i + 1;
      while (t[k] == '*') k++;
      if (t[k] == ')') { star = i; nstars = k - i - 1; break; }
    }
    if (t[i] == '(' || t[i] == '[') depth++;
    else if (t[i] == ')' || t[i] == ']') depth--;
  }
  if (star < 0) return NULL;
  const char* lp = t + star + 2 + nstars;
  while (*lp == ' ') lp++;
  if (*lp != '(' || n < 2 || t[n - 1] != ')') return NULL;
  // the parameter list must run to the end
  depth = 0;
  for (const char* c = lp; *c; c++) {
    if (*c == '(') depth++;
    else if (*c == ')' && --depth == 0 && c != t + n - 1) return NULL;
  }
  char rs[512];
  if (star >= (int)sizeof rs) return NULL;
  snprintf(rs, sizeof rs, "%.*s", star, t);
  struct type_t* ret = c_type(rs);
  if (!ret || ret->kind == TY_STRUCT || ret->kind == TY_ARRAY) return NULL;

  struct type_t* params[32];
  int np = 0, variadic = 0;
  const char* a = lp + 1;
  const char* end = t + n - 1;
  while (a < end) {
    while (*a == ' ') a++;
    const char* b = a;
    depth = 0;
    while (b < end && !(depth == 0 && *b == ',')) {
      if (*b == '(' || *b == '[') depth++;
      else if (*b == ')' || *b == ']') depth--;
      b++;
    }
    char ps[512];
    if (b - a >= (int)sizeof ps) return NULL;
    snprintf(ps, sizeof ps, "%.*s", (int)(b - a), a);
    int pl = (int)strlen(ps);
    while (pl > 0 && ps[pl - 1] == ' ') ps[--pl] = '\0';
    if (strcmp(ps, "...") == 0) variadic = 1;
    else if (strcmp(ps, "void") == 0 && np == 0 && b == end) {}
    else if (pl > 0) {
      struct type_t* pt = c_type(ps);
      if (!pt || pt->kind == TY_VOID || pt->kind == TY_STRUCT) return NULL;
      if (pt->kind == TY_ARRAY) pt = ptr_to(pt->base);
      if (np == 32) return NULL;
      params[np++] = pt;
    }
    a = b + 1;
  }
  if (np == 0 && !variadic && !strstr(lp, "void")) return NULL;   // 'int (*)()' takes anything: keep it a void*
  struct type_t* r = ptr_to(func_type(ret, params, np, variadic));
  for (int i = 1; i < nstars; i++) r = ptr_to(r);   // int (**)(int): where to store one
  return r;
}

static struct type_t* c_type(const char* spelled) {
  char t[512];
  ctype_clean(spelled, t, sizeof t);
  int n = (int)strlen(t);

  // function pointers become 'fn' types; anything nullC can't express stays a plain void*
  if (strstr(t, "(*)") || strstr(t, "(**")) { struct type_t* ft = c_fn_type(t); return ft ? ft : ptr_to(ty_void); }
  if (strstr(t, "(^)")) return ptr_to(ty_void);
  if (strchr(t, '(')) return NULL;

  // arrays: T[N]
  if (n > 0 && t[n - 1] == ']') {
    char* lb = strrchr(t, '[');
    int len = atoi(lb + 1);
    *lb = '\0';
    struct type_t* base = c_type(t);
    if (!base || base->kind == TY_VOID || !base->complete || len <= 0) return NULL;
    return array_of(base, len);
  }

  // pointers
  int stars = 0;
  while (n > 0 && (t[n - 1] == '*' || t[n - 1] == ' ')) {
    if (t[n - 1] == '*') stars++;
    t[--n] = '\0';
  }

  struct type_t* base = NULL;
  if (strncmp(t, "enum ", 5) == 0) base = ty_i32;
  else if (strncmp(t, "struct ", 7) == 0 || strncmp(t, "union ", 6) == 0) {
    struct cmap_t* m = cmap_find(t);
    base = m && m->ty ? m->ty : ty_opaque;
  }
  else if ((base = c_builtin(t))) {}
  else {
    struct cmap_t* m = cmap_find(t);
    if (m) base = m->ty ? m->ty : ty_opaque;
  }
  if (!base) return stars ? ptr_to(ty_void) : NULL;

  if (stars == 0) return base == ty_opaque || (base->kind == TY_STRUCT && !base->complete) ? NULL : base;
  if (base == ty_opaque) base = ty_void;     // pointer to something we can't see inside: void*
  for (int i = 0; i < stars; i++) base = ptr_to(base);
  return base;
}

// prefer clang's desugared spelling when it gives one (typedef chains resolved)
static struct type_t* c_type_of(struct json_t* decl) {
  struct json_t* ty = jget(decl, "type");
  const char* q = jstr(ty, "qualType");
  const char* d = jstr(ty, "desugaredQualType");
  struct type_t* t = q ? c_type(q) : NULL;
  if (!t && d) t = c_type(d);
  return t;
}

//==== registering what we found ========================================================

static int c_name_ok(struct parser_t* p, const char* name) {
  if (!name || !name[0] || name[0] == '_') return 0;
  int len = (int)strlen(name);
  if (lookup_keyword(name, len) != -1) return 0;
  return !find_func(p, name, len) && !find_global(p, name, len) && !find_const(p, name, len) && !find_named_type(p, name, len);
}

// C keeps struct tags apart from other names, so 'struct stat' and stat() can live together; in nullC
// 'stat s;' is the type and 'stat(path, &s)' the call
static int c_name_ok_beside(struct parser_t* p, const char* name, int is_func) {
  if (!name || !name[0] || name[0] == '_') return 0;
  int len = (int)strlen(name);
  if (lookup_keyword(name, len) != -1) return 0;
  if (find_global(p, name, len) || find_const(p, name, len)) return 0;
  return is_func ? !find_func(p, name, len) : !find_named_type(p, name, len);
}

static void c_add_const(struct parser_t* p, const char* name, long long v, int is_float, double fv) {
  if (!c_name_ok(p, name) || p->nconsts == MAX_CONSTS) return;
  struct const_t* c = &p->consts[p->nconsts++];
  c->name = strdup(name);
  c->len = (int)strlen(name);
  c->val = v;
  c->is_float = is_float;
  c->fval = fv;
}

// every C struct of an import; clang then gives the true offsets, sizes and alignments of all of them
// (bitfields, packed, #pragma pack, aligned fields, anonymous unions...): see c_layouts
struct lay_rec_t { struct type_t* st; struct json_t* decl; int is_union; int simple; };
static struct lay_rec_t* lay_recs;
static int nlay_recs, caplay_recs;

static void c_struct(struct parser_t* p, struct json_t* d, struct json_t* idmap_ids, struct type_t*** idmap_tys) {
  (void)idmap_ids; (void)idmap_tys;
  const char* tag = jstr(d, "tagUsed");
  const char* name = jstr(d, "name");
  int union_ = tag && strcmp(tag, "union") == 0;
  char key[300];
  struct type_t* placeholder = NULL;   // 'typedef struct Node Node;' came first: fill that type in
  if (name) {
    snprintf(key, sizeof key, "%s %s", union_ ? "union" : "struct", name);
    struct cmap_t* m = cmap_find(key);
    if (m && m->ty && (m->ty->complete || m->ty->nfields < 0)) return;   // already have (or wait for) its definition
    if (m && m->ty) placeholder = m->ty;
  }
  if (!jtrue(d, "completeDefinition")) {
    if (name && !cmap_find(key)) cmap_add(key, NULL);   // opaque
    return;
  }

  struct json_t* inner = jget(d, "inner");
  struct type_t* st = placeholder ? placeholder : calloc(1, sizeof(struct type_t));
  st->kind = TY_STRUCT;
  if (!placeholder) {
    st->name = name ? strdup(name) : "(unnamed)";
    st->name_len = (int)strlen(st->name);
  }
  st->align = 1;
  st->nfields = 0;
  // register it before the fields, so 'struct Node* next' inside points at this very type
  if (name && !placeholder) { if (cmap_find(key)) cmap_find(key)->ty = st; else cmap_add(key, st); placeholder = st; }
  const char* id = jstr(d, "id");
  if (id) {   // unnamed structs are picked up by the typedef that names them
    char idkey[64];
    snprintf(idkey, sizeof idkey, "#%s", id);
    cmap_add(idkey, st);
  }
  if (name && !st->cspell) st->cspell = strdup(key);
  if (name && c_name_ok_beside(p, name, 0)) add_named_type(p, strdup(name), (int)strlen(name), st);

  // nullC's own layout for plain structs; anything unusual waits for clang
  int cap = 8, offset = 0, simple = 1, biggest = 0;
  st->fields = malloc(sizeof(struct field_t) * cap);
  for (int i = 0; inner && i < inner->n && simple; i++) {
    struct json_t* f = inner->items[i];
    const char* k = jstr(f, "kind");
    if (!k) continue;
    if (strcmp(k, "FieldDecl") != 0) { if (strcmp(k, "FullComment") != 0) simple = 0; continue; }   // attributes, nested records
    if (jtrue(f, "isBitfield") || !jstr(f, "name") || jget(f, "inner")) { simple = 0; break; }        // (inner: an aligned attribute)
    struct type_t* ft = c_type_of(f);
    if (!ft || ft->kind == TY_VOID || !ft->complete) { simple = 0; break; }
    if (st->nfields == cap) { cap *= 2; st->fields = realloc(st->fields, sizeof(struct field_t) * cap); }
    if (union_) offset = 0;                     // a union's fields all start at 0
    offset = align_up(offset, ft->align);
    struct field_t* fd = &st->fields[st->nfields++];
    memset(fd, 0, sizeof *fd);
    fd->name = strdup(jstr(f, "name"));
    fd->len = (int)strlen(fd->name);
    fd->ty = ft;
    fd->offset = offset;
    offset += ft->size;
    if (offset > biggest) biggest = offset;
    if (ft->align > st->align) st->align = ft->align;
  }
  if (simple) {
    st->size = align_up(biggest, st->align);    // a union is as big as its biggest field
    st->complete = 1;
  } else {
    st->nfields = -1;   // waiting for clang (c_layouts)
    st->align = 1;
  }
  if (nlay_recs == caplay_recs) { caplay_recs = caplay_recs ? caplay_recs * 2 : 64; lay_recs = realloc(lay_recs, caplay_recs * sizeof *lay_recs); }
  lay_recs[nlay_recs].st = st;
  lay_recs[nlay_recs].decl = d;
  lay_recs[nlay_recs].is_union = union_;
  lay_recs[nlay_recs].simple = simple;
  nlay_recs++;
}

static const char* c_record_ref(struct json_t* d) {
  // a typedef's type tree points at its struct by id: ElaboratedType > RecordType > decl.id
  struct json_t* inner = jget(d, "inner");
  for (int i = 0; inner && i < inner->n; i++) {
    struct json_t* decl = jget(inner->items[i], "decl");
    if (decl) return jstr(decl, "id");
    const char* r = c_record_ref(inner->items[i]);
    if (r) return r;
  }
  return NULL;
}

static void c_typedef(struct parser_t* p, struct json_t* d) {
  const char* name = jstr(d, "name");
  if (!name || cmap_find(name)) return;
  struct type_t* t = NULL;
  const char* rid = c_record_ref(d);
  if (rid) {
    char idkey[64];
    snprintf(idkey, sizeof idkey, "#%s", rid);
    struct cmap_t* m = cmap_find(idkey);
    if (m) t = m->ty;
  }
  if (!t) t = c_type_of(d);
  if (!t) {
    // a typedef of an opaque struct, or of something nullC can't express
    struct json_t* ty = jget(d, "type");
    const char* q = jstr(ty, "qualType");
    if (q && (strncmp(q, "struct ", 7) == 0 || strncmp(q, "union ", 6) == 0)) {
      // usable only through a pointer, like sqlite3*: an incomplete struct type. C functions that take
      // 'sqlite3 **' or 'struct sqlite3 *' get this same type, so sqlite3_open(":memory:", &db) type-checks
      struct type_t* st = NULL;
      if (c_name_ok(p, name)) {
        st = calloc(1, sizeof(struct type_t));
        st->kind = TY_STRUCT;
        st->name = strdup(name);
        st->name_len = (int)strlen(name);
        st->align = 1;
        st->cspell = strdup(name);
        add_named_type(p, st->name, st->name_len, st);
      }
      cmap_add(name, st);
      struct cmap_t* tag = cmap_find(q);
      if (st && tag && !tag->ty) tag->ty = st;
      else if (st && !tag && !strchr(q, '(')) cmap_add(q, st);
    }
    return;
  }
  if (t->kind == TY_STRUCT && !t->cspell) t->cspell = strdup(name);
  cmap_add(name, t);
  if (c_name_ok(p, name) && t->kind != TY_VOID) add_named_type(p, strdup(name), (int)strlen(name), t);
}

static void c_enum(struct parser_t* p, struct json_t* d) {
  const char* name = jstr(d, "name");
  if (name) {
    char key[300];
    snprintf(key, sizeof key, "enum %s", name);
    cmap_add(key, ty_i32);
  }
  struct json_t* inner = jget(d, "inner");
  long long next = 0;
  for (int i = 0; inner && i < inner->n; i++) {
    struct json_t* c = inner->items[i];
    if (!jstr(c, "kind") || strcmp(jstr(c, "kind"), "EnumConstantDecl") != 0) continue;
    struct json_t* ci = jget(c, "inner");
    if (ci && ci->n > 0) {
      const char* v = jstr(ci->items[0], "value");
      if (v) next = strtoll(v, NULL, 10);
    }
    c_add_const(p, jstr(c, "name"), next, 0, 0);
    next++;
  }
}

// C functions we saw but can't call yet, and why: shown instead of a plain "undeclared function"
static struct { char* name; const char* why; } cskip[4096];
static int ncskip;

static void c_skip(const char* name, const char* why) {
  if (ncskip < 4096) { cskip[ncskip].name = strdup(name); cskip[ncskip].why = why; ncskip++; }
}

static const char* c_skip_reason(const char* name, int len) {
  for (int i = ncskip - 1; i >= 0; i--) if (name_eq(cskip[i].name, (int)strlen(cskip[i].name), name, len)) return cskip[i].why;
  return NULL;
}

// "const V" -> "V": a struct type we can write to through a pointer
static void c_strip_qualifiers(char* t) {
  for (;;) {
    if (strncmp(t, "const ", 6) == 0) memmove(t, t + 6, strlen(t + 6) + 1);
    else if (strncmp(t, "volatile ", 9) == 0) memmove(t, t + 9, strlen(t + 9) + 1);
    else break;
  }
}

// a parameter or return type we can write in the C helper as "<type> <name>"
static int c_simple_spelling(const char* q) {
  return q && !strchr(q, '(') && !strchr(q, '[');
}

static void c_function(struct parser_t* p, struct json_t* d) {
  const char* name = jstr(d, "name");
  if (!c_name_ok_beside(p, name, 1)) return;
  const char* sc = jstr(d, "storageClass");
  int is_static = (sc && strcmp(sc, "static") == 0) || jtrue(d, "inline");   // header-only (static / inline): no symbol to call, so it needs a C helper

  // return type: everything before the parameter list in "ret (params)"
  const char* q = jstr(jget(d, "type"), "qualType");
  if (!q) return;
  int len = (int)strlen(q), depth = 0, open = -1;
  const char* attr = strstr(q, " __attribute__");   // e.g. "void (int) __attribute__((noreturn))"
  if (attr) len = (int)(attr - q);
  for (int i = len - 1; i >= 0; i--) {
    if (q[i] == ')') depth++;
    if (q[i] == '(') { depth--; if (depth == 0) { open = i; break; } }
  }
  if (open <= 0) return;
  char rt[512];
  snprintf(rt, sizeof rt, "%.*s", open, q);
  // a function that returns a function pointer: "int (*(const BIO_METHOD *))(BIO *, int)" returns "int (*)(BIO *, int)"
  const char* fp = strstr(q, "(*(");
  if (fp && fp - q < open) {
    int dd = 0, j = -1;
    for (int i = (int)(fp - q) + 2; i < len; i++) {
      if (q[i] == '(') dd++;
      else if (q[i] == ')' && --dd == 0) { j = i; break; }
    }
    if (j > 0 && q[j + 1] == ')') snprintf(rt, sizeof rt, "%.*s(*)%.*s", (int)(fp - q), q, len - (j + 2), q + j + 2);
  }
  while (strlen(rt) > 0 && rt[strlen(rt) - 1] == ' ') rt[strlen(rt) - 1] = '\0';
  struct type_t* ret = c_type(rt);
  if (!ret || ret->kind == TY_ARRAY) { c_skip(name, "its return type isn't supported by nullC yet (long double, or a type C can only point at)"); return; }
  int sret = ret->kind == TY_STRUCT;
  if (sret && !ret->complete) { c_skip(name, "it returns a struct nullC can't see inside (it is only declared in the header)"); return; }
  c_strip_qualifiers(rt);   // 'const V f()' returns a V
  int wrap = is_static || sret;

  struct type_t* params[32];
  const char* pspell[32];
  int np = 0;
  struct json_t* inner = jget(d, "inner");
  for (int i = 0; inner && i < inner->n; i++) {
    struct json_t* a = inner->items[i];
    if (!jstr(a, "kind") || strcmp(jstr(a, "kind"), "ParmVarDecl") != 0) continue;
    if (np == 32) { c_skip(name, "it has more than 32 parameters"); return; }
    struct type_t* t = c_type_of(a);
    if (!t || t->kind == TY_VOID) { c_skip(name, "one of its parameter types isn't supported by nullC yet (long double, or a type C can only point at)"); return; }
    if (t->kind == TY_STRUCT) {
      if (!t->complete) { c_skip(name, "it takes a struct nullC can't see inside (it is only declared in the header)"); return; }
      wrap = 1;
    }
    if (t->kind == TY_ARRAY) t = ptr_to(t->base);
    pspell[np] = jstr(jget(a, "type"), "qualType");
    params[np++] = t;
  }

  char* def = NULL;
  if (wrap) {
    // the C helper: structs come in as pointers, a struct result goes out through one
    if (jtrue(d, "variadic")) { c_skip(name, "it takes a struct by value together with '...', which nullC can't call yet"); return; }
    // a type C can't write before a name, like 'int (*)(int)', is spelled __typeof__(int (*)(int))
    char b[8192];
    int n = 0;
    if (sret) n += snprintf(b + n, sizeof b - n, "void __nullc_w_%s(%s* r", name, rt);
    else if (c_simple_spelling(rt)) n += snprintf(b + n, sizeof b - n, "%s __nullc_w_%s(", rt, name);
    else n += snprintf(b + n, sizeof b - n, "__typeof__(%s) __nullc_w_%s(", rt, name);
    for (int i = 0; i < np; i++) {
      const char* sep = (i || sret) ? ", " : "";
      if (params[i]->kind == TY_STRUCT) {
        char ps[512];
        snprintf(ps, sizeof ps, "%s", pspell[i]);
        c_strip_qualifiers(ps);
        n += snprintf(b + n, sizeof b - n, "%s%s const* a%d", sep, ps, i);
      }
      else if (c_simple_spelling(pspell[i])) n += snprintf(b + n, sizeof b - n, "%s%s a%d", sep, pspell[i], i);
      else n += snprintf(b + n, sizeof b - n, "%s__typeof__(%s) a%d", sep, pspell[i], i);
    }
    if (np == 0 && !sret) n += snprintf(b + n, sizeof b - n, "void");
    if (sret) n += snprintf(b + n, sizeof b - n, ") { *r = %s(", name);
    else if (ret->kind == TY_VOID) n += snprintf(b + n, sizeof b - n, ") { %s(", name);
    else n += snprintf(b + n, sizeof b - n, ") { return %s(", name);
    for (int i = 0; i < np; i++)
      n += snprintf(b + n, sizeof b - n, "%s%sa%d", i ? ", " : "", params[i]->kind == TY_STRUCT ? "*" : "", i);
    n += snprintf(b + n, sizeof b - n, "); }\n");
    if (n >= (int)sizeof b) return;
    def = strdup(b);
  }

  if (p->nfuncs == MAX_FUNCS) return;
  struct func_t* f = &p->funcs[p->nfuncs++];
  memset(f, 0, sizeof(*f));
  f->name = strdup(name);
  f->len = (int)strlen(name);
  f->ret = ret;
  f->nparams = np;
  for (int i = 0; i < np; i++) f->params[i] = params[i];
  f->variadic = jtrue(d, "variadic");
  f->is_extern = 1;
  f->wrap = wrap;
  f->sret = sret;
  f->wrap_def = def;
  f->src = err_src;
  f->file = err_file;
}

// every extern variable clang showed us, even __hidden ones, so '#define stdout __stdoutp' can point at it
static struct cmap_t* cvars;
static int ncvars, capcvars;

static void c_add_global(struct parser_t* p, const char* name, const char* sym, struct type_t* t) {
  if (!c_name_ok(p, name) || p->nglobals == MAX_GLOBALS) return;
  struct var_t* g = &p->globals[p->nglobals++];
  memset(g, 0, sizeof(*g));
  g->name = strdup(name);
  g->len = (int)strlen(name);
  g->sym = strdup(sym);
  g->ty = t;
  g->is_extern = 1;
}

static void c_variable(struct parser_t* p, struct json_t* d) {
  const char* name = jstr(d, "name");
  const char* sc = jstr(d, "storageClass");
  if (!name || !sc || strcmp(sc, "extern") != 0) return;
  struct type_t* t = c_type_of(d);
  if (!t || t->kind == TY_VOID || !t->complete) return;
  if (ncvars == capcvars) {
    capcvars = capcvars ? capcvars * 2 : 64;
    cvars = realloc(cvars, sizeof(struct cmap_t) * capcvars);
  }
  cvars[ncvars].name = strdup(name);
  cvars[ncvars].ty = t;
  ncvars++;
  c_add_global(p, name, name, t);
}

//==== #define constants ==================================================================

struct mexpr_t {
  const char* s;
  struct parser_t* p;
  int ok;
  int is_float;
};

static double mx_or(struct mexpr_t* m);

static void mx_ws(struct mexpr_t* m) { while (*m->s == ' ' || *m->s == '\t') m->s++; }

static double mx_atom(struct mexpr_t* m) {
  mx_ws(m);
  const char* s = m->s;
  if (*s == '(') {
    m->s++;
    double v = mx_or(m);
    mx_ws(m);
    if (*m->s != ')') { m->ok = 0; return 0; }
    m->s++;
    return v;
  }
  if (*s == '-') { m->s++; return -mx_atom(m); }
  if (*s == '+') { m->s++; return mx_atom(m); }
  if (*s == '~') { m->s++; double v = mx_atom(m); return (double)~(long long)v; }
  if (isnumber_(*s) || (*s == '.' && isnumber_(s[1]))) {
    char* end;
    double v;
    if (s[0] == '0' && (s[1] == 'x' || s[1] == 'X')) v = (double)strtoull(s, &end, 16);
    else if (s[0] == '0' && (s[1] == 'b' || s[1] == 'B')) v = (double)strtoull(s + 2, &end, 2);
    else if (s[0] == '0' && isnumber_(s[1]) && !strpbrk(s, ".eE")) v = (double)strtoull(s, &end, 8);   // 0755 is octal
    else {
      unsigned long long iv = strtoull(s, &end, 10);
      if (*end == '.' || *end == 'e' || *end == 'E') { v = strtod(s, &end); m->is_float = 1; }
      else v = (double)iv;
    }
    while (*end == 'u' || *end == 'U' || *end == 'l' || *end == 'L' || *end == 'f' || *end == 'F') end++;
    if (my_isalnum(*end)) { m->ok = 0; return 0; }
    m->s = end;
    return v;
  }
  if (my_isalpha(*s)) {
    const char* w = s;
    while (my_isalnum(*s)) s++;
    struct const_t* c = find_const(m->p, w, (int)(s - w));
    if (!c) { m->ok = 0; return 0; }
    m->s = s;
    if (c->is_float) { m->is_float = 1; return c->fval; }
    return (double)c->val;
  }
  m->ok = 0;
  return 0;
}

static double mx_mul(struct mexpr_t* m) {
  double v = mx_atom(m);
  for (;;) {
    mx_ws(m);
    char c = *m->s;
    if (c != '*' && c != '/' && c != '%') return v;
    m->s++;
    double r = mx_atom(m);
    if (c == '*') v *= r;
    else if (r == 0) { m->ok = 0; return 0; }
    else if (c == '/') v = m->is_float ? v / r : (double)((long long)v / (long long)r);
    else v = (double)((long long)v % (long long)r);
  }
}

static double mx_add(struct mexpr_t* m) {
  double v = mx_mul(m);
  for (;;) {
    mx_ws(m);
    char c = *m->s;
    if ((c != '+' && c != '-')) return v;
    m->s++;
    double r = mx_mul(m);
    v = c == '+' ? v + r : v - r;
  }
}

static double mx_shift(struct mexpr_t* m) {
  double v = mx_add(m);
  for (;;) {
    mx_ws(m);
    if ((m->s[0] == '<' && m->s[1] == '<') || (m->s[0] == '>' && m->s[1] == '>')) {
      int left = m->s[0] == '<';
      m->s += 2;
      long long r = (long long)mx_add(m);
      if (r < 0 || r > 62) { m->ok = 0; return 0; }
      v = left ? (double)((long long)v << r) : (double)((long long)v >> r);
      continue;
    }
    return v;
  }
}

static double mx_or(struct mexpr_t* m) {
  double v = mx_shift(m);
  for (;;) {
    mx_ws(m);
    char c = *m->s;
    if ((c != '|' && c != '&' && c != '^') || m->s[1] == c) return v;
    m->s++;
    long long r = (long long)mx_shift(m);
    long long a = (long long)v;
    v = (double)(c == '|' ? (a | r) : c == '&' ? (a & r) : (a ^ r));
  }
}

// 42, (42), -42, 0x2A, 052, 42L: one literal, maybe negated and in parens (not -1u, which wraps)
static int c_plain_int(const char* v) {
  int neg = 0, depth = 0;
  while (*v == ' ' || *v == '(') { if (*v == '(') depth++; v++; }
  if (*v == '-') { neg = 1; v++; }
  while (*v == ' ' || *v == '(') { if (*v == '(') depth++; v++; }
  if (!isnumber_(*v)) return 0;
  while (my_isalnum(*v)) { if (neg && (*v == 'u' || *v == 'U')) return 0; v++; }
  while (*v == ' ' || *v == ')') { if (*v == ')') depth--; v++; }
  return *v == '\0' && depth == 0;
}

static void c_macros(struct parser_t* p, const char* text) {
  // two passes, so a macro can use one defined after it
  for (int pass = 0; pass < 2; pass++) {
    const char* line = text;
    while (line && *line) {
      const char* next = strchr(line, '\n');
      int ll = next ? (int)(next - line) : (int)strlen(line);
      if (ll > 8 && strncmp(line, "#define ", 8) == 0) {
        const char* nm = line + 8;
        const char* e = nm;
        while (my_isalnum(*e)) e++;
        if (*e == ' ' && nm[0] != '_' && e > nm) {
          char name[256];
          snprintf(name, sizeof name, "%.*s", (int)(e - nm), nm);
          char val[512];
          snprintf(val, sizeof val, "%.*s", ll - (int)(e + 1 - line), e + 1);
          // '#define stdout __stdoutp': a name for a C variable
          int alias = 0;
          for (int i = 0; i < ncvars && pass == 0; i++) {
            if (strcmp(cvars[i].name, val) == 0) { c_add_global(p, name, cvars[i].name, cvars[i].ty); alias = 1; break; }
          }
          if (!alias && !find_const(p, name, (int)strlen(name))) {
            struct mexpr_t m = { val, p, 1, 0 };
            double v = mx_or(&m);
            mx_ws(&m);
            if (m.ok && *m.s == '\0') {
              if (m.is_float) c_add_const(p, name, 0, 1, v);
              // integers: only a plain number here. Anything with operators, names, unsigned wrap-around or
              // more than 53 bits goes to clang's probe, which knows C's integer rules exactly
              else if (c_plain_int(val) && v > -9007199254740992.0 && v < 9007199254740992.0) c_add_const(p, name, (long long)v, 0, 0);
            }
          }
        }
      }
      line = next ? next + 1 : NULL;
    }
  }
}

//==== running clang =====================================================================

static char* temp_path(const char* ext) {
  static int counter = 0;
  char b[1024];
#ifdef _WIN32
  const char* dir = getenv("TEMP");
  if (!dir) dir = ".";
  snprintf(b, sizeof b, "%s\\nullc_h_%d_%d%s", dir, (int)_getpid(), counter++, ext);
#else
  const char* dir = getenv("TMPDIR");
  if (!dir) dir = "/tmp";
  snprintf(b, sizeof b, "%s/nullc_h_%d_%d%s", dir, (int)getpid(), counter++, ext);
#endif
  return strdup(b);
}

// every imported C header and its -I folder: the generated C helpers include them too
static char* wrap_headers[MAX_IMPORTS];
static char* wrap_dirs[MAX_IMPORTS];
static int nwrap_headers;

//==== C macros clang has to look at =====================================================
// the small evaluator above only knows numbers. For everything else, nullC writes a probe file and lets clang
// say what each macro is:
//   enum { e = (M) };                     an integer constant (casts, sizeof, CLOCKS_PER_SEC...)
//   __auto_type v = (M);                  a value, and its type (RAYWHITE, "strings", stdout...)
//   __typeof__(M)* a = &(M);              something you can assign to (errno)
//   typedef M t;                          a type (#define Bool int)
// then registers constants, aliases, types, or tiny C helpers that return the value.

static int c_macro_probe_ok(const char* v) {
  // only whole expressions: balanced brackets, no ';', no top-level ',', not empty,
  // and not a bare { initializer } (inside the probe's parens it would turn into a GNU statement expression)
  while (*v == ' ' || *v == '\t') v++;
  if (*v == '{') return 0;
  int depth = 0, any = 0;
  for (const char* c = v; *c; c++) {
    if (*c == '"' || *c == '\'') {
      char q = *c++;
      while (*c && *c != q) { if (*c == '\\' && c[1]) c++; c++; }
      if (!*c) return 0;
      any = 1;
      continue;
    }
    if (*c == '{' && depth == 0) {              // (Color){ 1, 2, 3 } is fine, a bare initializer list is not
      const char* b = c;
      while (b > v && (b[-1] == ' ' || b[-1] == '\t')) b--;
      if (b == v || b[-1] != ')') return 0;
    }
    if (*c == '(' || *c == '[' || *c == '{') depth++;
    else if (*c == ')' || *c == ']' || *c == '}') { if (--depth < 0) return 0; }
    else if (*c == ';' || *c == '#' || *c == '\\') return 0;
    else if (*c == ',' && depth == 0) return 0;
    if (*c != ' ' && *c != '\t') any = 1;
  }
  return depth == 0 && any;
}

// the expression under parens and implicit casts
static struct json_t* c_probe_core(struct json_t* e) {
  while (e) {
    const char* k = jstr(e, "kind");
    if (!k) return e;
    if (strcmp(k, "ParenExpr") && strcmp(k, "ImplicitCastExpr")) return e;
    struct json_t* in = jget(e, "inner");
    if (!in || in->type != J_ARR || in->n != 1) return e;
    e = in->items[0];
  }
  return e;
}

static struct json_t* c_probe_first(struct json_t* o, const char* kind) {
  if (!o || o->type != J_OBJ) return NULL;
  const char* k = jstr(o, "kind");
  if (k && strcmp(k, kind) == 0) return o;
  struct json_t* in = jget(o, "inner");
  for (int i = 0; in && in->type == J_ARR && i < in->n; i++) {
    struct json_t* r = c_probe_first(in->items[i], kind);
    if (r) return r;
  }
  return NULL;
}

static int c_probe_has(struct json_t* o, const char* key, const char* val) {
  if (!o || o->type != J_OBJ) return 0;
  const char* v = jstr(o, key);
  if (v && strcmp(v, val) == 0) return 1;
  struct json_t* in = jget(o, "inner");
  for (int i = 0; in && in->type == J_ARR && i < in->n; i++) if (c_probe_has(in->items[i], key, val)) return 1;
  return 0;
}

static struct json_t* c_probe_var(struct json_t* o, const char* name) {
  if (!o || o->type != J_OBJ) return NULL;
  const char* k = jstr(o, "kind");
  const char* n = jstr(o, "name");
  if (k && n && strcmp(k, "VarDecl") == 0 && strcmp(n, name) == 0) return o;
  struct json_t* in = jget(o, "inner");
  for (int i = 0; in && in->type == J_ARR && i < in->n; i++) {
    struct json_t* r = c_probe_var(in->items[i], name);
    if (r) return r;
  }
  return NULL;
}

static void c_add_getter(struct parser_t* p, const char* name, struct type_t* t, const char* spell, int lvalue) {
  if (!c_name_ok(p, name) || p->nfuncs == MAX_FUNCS) return;
  char b[1024];
  int sret = !lvalue && t->kind == TY_STRUCT;
  int n;
  if (lvalue) n = snprintf(b, sizeof b, "__typeof__(%s)* __nullc_w_%s(void) { return &(%s); }\n", name, name, name);
  else if (sret) n = snprintf(b, sizeof b, "void __nullc_w_%s(%s* r) { *r = (%s); }\n", name, spell, name);
  else n = snprintf(b, sizeof b, "%s __nullc_w_%s(void) { return (%s); }\n", spell, name, name);
  if (n >= (int)sizeof b) return;
  struct func_t* f = &p->funcs[p->nfuncs++];
  memset(f, 0, sizeof(*f));
  f->name = strdup(name);
  f->len = (int)strlen(name);
  f->ret = lvalue ? ptr_to(t) : t;
  f->is_extern = 1;
  f->wrap = 1;
  f->sret = sret;
  f->getter = lvalue ? 2 : 1;
  f->wrap_def = strdup(b);
  f->src = err_src;
  f->file = err_file;
}

static int clang_cached(const char* base, const char* src, const char* out, const char* err);

static void c_macro_probes(struct parser_t* p, const char* macros, const char* cfile, const char* header,
                           const char* cc, const char* dir, const char* cflags) {
  if (!macros) return;
  // the macros nothing else understood
  char** names = NULL;
  int nn = 0, cap = 0;
  for (const char* line = macros; line && *line; ) {
    const char* next = strchr(line, '\n');
    int ll = next ? (int)(next - line) : (int)strlen(line);
    if (ll > 8 && strncmp(line, "#define ", 8) == 0) {
      const char* nm = line + 8;
      const char* e = nm;
      while (my_isalnum(*e)) e++;
      int nl = (int)(e - nm);
      if (*e == ' ' && nl > 0 && nm[0] != '_' && nl < 200) {
        char name[256], val[4096];
        snprintf(name, sizeof name, "%.*s", nl, nm);
        snprintf(val, sizeof val, "%.*s", ll - (int)(e + 1 - line), e + 1);
        if (c_name_ok(p, name) && c_macro_probe_ok(val)) {
          if (nn == cap) { cap = cap ? cap * 2 : 256; names = realloc(names, cap * sizeof(char*)); }
          names[nn++] = strdup(name);
        }
      }
    }
    line = next ? next + 1 : NULL;
  }
  if (nn == 0) { free(names); return; }

  // two rounds: integer constants first (most macros, and cheap), then the other probes for what's left
  struct json_t** pe = calloc(nn, sizeof *pe);
  struct json_t** pv = calloc(nn, sizeof *pv);
  struct json_t** pa = calloc(nn, sizeof *pa);
  struct json_t** pt = calloc(nn, sizeof *pt);
  char* done = calloc(nn, 1);
  char* jfile = temp_path(".json");
  for (int round = 0; round < 3; round++) {
    FILE* f = fopen(cfile, "wb");
    if (!f) break;
    fprintf(f, "#include \"%s\"\n", header);
    int any = 0;
    for (int i = 0; i < nn; i++) {
      const char* m = names[i];
      if (done[i]) continue;
      any = 1;
      if (round == 0) fprintf(f, "enum { __nullc_pe_%d = (%s) };\n", i, m);
      else if (round == 1)
        fprintf(f, "void __nullc_pv_%d(void) { __auto_type __v = (%s); (void)__v; __typeof__(%s)* __a = &(%s); (void)__a; }\n", i, m, m, m);
      else fprintf(f, "typedef %s __nullc_pt_%d;\n", m, i);
    }
    fclose(f);
    if (!any) break;

    char cmd[16384];
    snprintf(cmd, sizeof cmd, "%s", cc ? cc : "clang");
    append_arg(cmd, sizeof cmd, "-x");
    append_arg(cmd, sizeof cmd, "c");
    append_arg(cmd, sizeof cmd, "-fsyntax-only");
    append_arg(cmd, sizeof cmd, "-ferror-limit=0");
    append_arg(cmd, sizeof cmd, "-w");
    append_arg(cmd, sizeof cmd, "-Xclang");
    append_arg(cmd, sizeof cmd, "-ast-dump=json");
    append_arg(cmd, sizeof cmd, "-Xclang");
    append_arg(cmd, sizeof cmd, "-ast-dump-filter=__nullc_p");
    append_arg(cmd, sizeof cmd, dir);
    for (int i = 0; i < nfw_dirs; i++) append_arg(cmd, sizeof cmd, fw_dirs[i]);
    if (cflags) { size_t n = strlen(cmd); snprintf(cmd + n, sizeof cmd - n, " %s", cflags); }
    char* efile = temp_path(".txt");
    clang_cached(cmd, cfile, jfile, efile);     // errors are expected: most probes fail on purpose
    char* json = read_file(jfile);
    remove(cfile); remove(jfile); remove(efile); free(efile);
    if (!json) break;

    struct jreader_t r = { json, 0, strlen(json) };
    for (;;) {
      json_ws(&r);
      if (r.pos >= r.len || json[r.pos] != '{') break;
      struct json_t* d = json_value(&r);
      const char* nm = jstr(d, "name");
      if (!nm || strncmp(nm, "__nullc_p", 9) != 0 || !nm[9] || nm[10] != '_') continue;
      int i = atoi(nm + 11);
      if (i < 0 || i >= nn) continue;
      if (nm[9] == 'e') pe[i] = d;
      else if (nm[9] == 'v') { pv[i] = c_probe_var(d, "__v"); pa[i] = c_probe_var(d, "__a"); }
      else if (nm[9] == 't') pt[i] = d;
    }

    if (round == 0) {
      // an integer constant
      for (int i = 0; i < nn; i++) {
        struct json_t* ce = c_probe_first(pe[i], "ConstantExpr");
        const char* val = jstr(ce, "value");
        if (!val || jtrue(pe[i], "isInvalid") || c_probe_first(pe[i], "RecoveryExpr")) continue;
        done[i] = 1;
        const char* name = names[i];
        if (!c_name_ok(p, name)) continue;
        long long v = val[0] == '-' ? strtoll(val, NULL, 10) : (long long)strtoull(val, NULL, 10);
        c_add_const(p, name, v, 0, 0);
        struct type_t* ct = c_type_of(ce);
        struct const_t* k = find_const(p, name, (int)strlen(name));
        if (k && ct && ct->kind == TY_INT && ct->size == 8) k->cty = ct;
      }
    }
    if (round == 1)    // a value: no need to ask whether it's a type
      for (int i = 0; i < nn; i++)
        if (!done[i] && pv[i] && !jtrue(pv[i], "isInvalid") && !c_probe_first(pv[i], "RecoveryExpr")) done[i] = 2;
  }
  free(jfile);

  for (int i = 0; i < nn; i++) {
    const char* name = names[i];
    if (!c_name_ok(p, name)) continue;
    if (done[i] == 1) continue;
    struct json_t* v = pv[i];
    if (v && !jtrue(v, "isInvalid") && !c_probe_first(v, "RecoveryExpr") && !c_probe_first(v, "StmtExpr")) {
      struct json_t* vin = jget(v, "inner");
      struct json_t* e = c_probe_core(vin && vin->type == J_ARR && vin->n > 0 ? vin->items[vin->n - 1] : NULL);
      const char* ek = jstr(e, "kind");
      // another name for a function or variable nullC already has
      if (ek && strcmp(ek, "DeclRefExpr") == 0) {
        struct json_t* rd = jget(e, "referencedDecl");
        const char* rk = jstr(rd, "kind");
        const char* rn = jstr(rd, "name");
        if (rk && rn && strcmp(rk, "FunctionDecl") == 0) {
          struct func_t* target = find_func(p, rn, (int)strlen(rn));
          if (target && p->nfuncs < MAX_FUNCS && c_name_ok(p, name)) {
            int ti = (int)(target - p->funcs);
            struct func_t* f = &p->funcs[p->nfuncs++];
            *f = *target;
            f->name = strdup(name);
            f->len = (int)strlen(name);
            f->alias = ti + 1;
            f->used = 0;
          }
          continue;
        }
        if (rk && rn && strcmp(rk, "VarDecl") == 0) {
          struct var_t* g = find_global(p, rn, (int)strlen(rn));
          if (g) { c_add_global(p, name, g->sym ? g->sym : rn, g->ty); continue; }
        }
      }
      if (c_probe_has(e, "castKind", "FunctionToPointerDecay") && e == c_probe_core(e) && ek && strcmp(ek, "DeclRefExpr") == 0) continue;
      struct type_t* t = c_type_of(v);
      const char* spell = jstr(jget(v, "type"), "qualType");
      if (!t || t->kind == TY_VOID || t->kind == TY_ARRAY || !spell) continue;
      if (t->kind == TY_STRUCT && !t->complete) continue;
      if (strstr(spell, "unnamed") || strstr(spell, "anonymous")) continue;
      int arr = 0;
      if (vin && vin->type == J_ARR && vin->n > 0) {
        struct json_t* top = vin->items[vin->n - 1];
        const char* ck = jstr(top, "castKind");
        if (ck && (strcmp(ck, "ArrayToPointerDecay") == 0 || strcmp(ck, "FunctionToPointerDecay") == 0)) arr = 1;
      }
      int lvalue = !arr && !c_probe_first(v, "CompoundLiteralExpr") && pa[i] && !jtrue(pa[i], "isInvalid") && !c_probe_first(pa[i], "RecoveryExpr") && c_probe_has(pa[i], "opcode", "&");
      char sp[512];
      snprintf(sp, sizeof sp, "%s", spell);
      c_strip_qualifiers(sp);
      char tsp[600];
      if (!c_simple_spelling(sp)) { snprintf(tsp, sizeof tsp, "__typeof__(%s)", sp); c_add_getter(p, name, t, tsp, lvalue); }
      else c_add_getter(p, name, t, sp, lvalue);
      continue;
    }
    // a type
    if (pt[i] && !jtrue(pt[i], "isInvalid")) {
      const char* q = jstr(jget(pt[i], "type"), "qualType");
      struct type_t* t = q ? find_named_type(p, q, (int)strlen(q)) : NULL;   // keeps opaque types like pcre2_code_8
      if (!t) t = c_type_of(pt[i]);
      if (t && c_name_ok(p, name)) add_named_type(p, strdup(name), (int)strlen(name), t);
    }
  }
  free(pe); free(pv); free(pa); free(pt); free(done);
  for (int i = 0; i < nn; i++) free(names[i]);
  free(names);
}


//==== struct layouts from clang =========================================================
// nullC lays out plain structs itself, but C has bitfields, packed structs, #pragma pack, aligned fields and
// anonymous unions. So clang is asked where every field of every imported struct really is:
//   enum { y = __builtin_offsetof(struct X, field) };   enum { y = sizeof(struct X) };   ...
// and, for bitfields, its record layout dump (-fdump-record-layouts-simple) gives their bit offsets.
// A field nullC can't hold (long double, a bitfield inside an anonymous union) is left out; the struct
// keeps its true size, so everything else in it still works.

struct lay_f_t { struct field_t f; char path[512]; int didx; int bitw; long long off; int got; };
struct lay_e_t { struct type_t* st; int top; char path[512]; int nf, capf; struct lay_f_t* fs;
                 long long size, align, base; int got_size, got_align, got_base; };
static struct lay_e_t* lay_es;
static int nlay_es, caplay_es;

static int lay_new_entry(struct type_t* st, int top, const char* path) {
  if (nlay_es == caplay_es) { caplay_es = caplay_es ? caplay_es * 2 : 64; lay_es = realloc(lay_es, caplay_es * sizeof *lay_es); }
  struct lay_e_t* e = &lay_es[nlay_es];
  memset(e, 0, sizeof *e);
  e->st = st;
  e->top = top < 0 ? nlay_es : top;
  snprintf(e->path, sizeof e->path, "%s", path);
  return nlay_es++;
}

static void lay_add_field(int ei, const char* name, struct type_t* ty, int didx, int bitw) {
  struct lay_e_t* e = &lay_es[ei];
  if (e->nf == e->capf) { e->capf = e->capf ? e->capf * 2 : 8; e->fs = realloc(e->fs, e->capf * sizeof *e->fs); }
  struct lay_f_t* f = &e->fs[e->nf++];
  memset(f, 0, sizeof *f);
  f->f.name = strdup(name);
  f->f.len = (int)strlen(name);
  f->f.ty = ty;
  f->didx = didx;
  f->bitw = bitw;
  snprintf(f->path, sizeof f->path, "%s%s", e->path, name);
}

static int lay_unnamed_type(const char* q) {
  return q && (strstr(q, "(unnamed") || strstr(q, "(anonymous"));
}

// the fields of one record (inanon: we are inside an anonymous struct/union member, whose fields belong to ei)
static void lay_collect(int ei, struct json_t* decl, int inanon) {
  struct json_t* inner = jget(decl, "inner");
  struct json_t* prev = NULL;   // the nested record a following field uses
  int didx = 0;
  for (int i = 0; inner && i < inner->n; i++) {
    struct json_t* f = inner->items[i];
    const char* k = jstr(f, "kind");
    if (!k) continue;
    if (strcmp(k, "RecordDecl") == 0) { prev = f; continue; }
    if (strcmp(k, "FieldDecl") != 0) continue;
    int my = didx++;
    const char* name = jstr(f, "name");
    const char* q = jstr(jget(f, "type"), "qualType");
    if (jtrue(f, "isBitfield")) {
      if (!name || inanon || lay_es[ei].top != ei) continue;   // padding, or bits clang won't show us
      struct json_t* ce = c_probe_first(f, "ConstantExpr");
      const char* w = jstr(ce, "value");
      struct type_t* t = c_type_of(f);
      if (!w || !t || t->kind != TY_INT || atoi(w) <= 0 || atoi(w) > 64) continue;
      lay_add_field(ei, name, t, my, atoi(w));
      continue;
    }
    if (!name) {   // struct { union { int i; float f; }; }: its fields are the outer struct's
      if (prev && lay_unnamed_type(q)) lay_collect(ei, prev, 1);
      prev = NULL;
      continue;
    }
    struct type_t* t = NULL;
    if (prev && lay_unnamed_type(q) && !strchr(q, '[')) {   // struct { struct { int x; } inner; }
      struct type_t* nst = calloc(1, sizeof(struct type_t));
      nst->kind = TY_STRUCT;
      nst->name = strdup(name);
      nst->name_len = (int)strlen(name);
      nst->align = 1;
      nst->nfields = -1;
      char path[1100];
      snprintf(path, sizeof path, "%s%s.", lay_es[ei].path, name);
      if (strlen(path) >= 500) continue;
      int ni = lay_new_entry(nst, lay_es[ei].top, path);
      lay_collect(ni, prev, 0);
      t = nst;
    }
    else if (!lay_unnamed_type(q)) t = c_type_of(f);
    prev = NULL;
    if (!t || t->kind == TY_VOID) continue;
    if (t->kind == TY_ARRAY && t->base->kind == TY_VOID) continue;
    lay_add_field(ei, name, t, my, 0);
  }
}

static void c_layouts(struct parser_t* p, int from, const char* header, const char* cfile, const char* cc, const char* dir, const char* cflags) {
  (void)p;
  nlay_es = 0;
  for (int i = from; i < nlay_recs; i++) {
    struct type_t* st = lay_recs[i].st;
    if (!st->cspell) { if (st->nfields < 0) st->nfields = 0; continue; }   // no C name to ask about
    int ei = lay_new_entry(st, -1, "");
    lay_collect(ei, lay_recs[i].decl, 0);
  }
  if (nlay_es == 0) return;

  FILE* f = fopen(cfile, "wb");
  if (!f) return;
  fprintf(f, "#include \"%s\"\n", header);
  int bits = 0;
  for (int i = 0; i < nlay_es; i++) {
    struct lay_e_t* e = &lay_es[i];
    const char* S = lay_es[e->top].st->cspell;
    if (e->top == i) {
      fprintf(f, "enum { __nullc_y%d_s = sizeof(%s) };\nenum { __nullc_y%d_a = _Alignof(%s) };\n", i, S, i, S);
    } else {
      char d[512];
      snprintf(d, sizeof d, "%s", e->path);
      d[strlen(d) - 1] = '\0';   // the trailing '.'
      fprintf(f, "enum { __nullc_y%d_b = __builtin_offsetof(%s, %s) };\n", i, S, d);
      fprintf(f, "enum { __nullc_y%d_s = sizeof(((%s*)0)->%s) };\n", i, S, d);
      fprintf(f, "enum { __nullc_y%d_a = _Alignof(__typeof__(((%s*)0)->%s)) };\n", i, S, d);
    }
    for (int k = 0; k < e->nf; k++) {
      if (e->fs[k].bitw) { bits = 1; continue; }
      fprintf(f, "enum { __nullc_y%d_f%d = __builtin_offsetof(%s, %s) };\n", i, k, S, e->fs[k].path);
    }
  }
  fclose(f);

  char cmd[16384];
  snprintf(cmd, sizeof cmd, "%s", cc ? cc : "clang");
  append_arg(cmd, sizeof cmd, "-x");
  append_arg(cmd, sizeof cmd, "c");
  append_arg(cmd, sizeof cmd, "-fsyntax-only");
  append_arg(cmd, sizeof cmd, "-ferror-limit=0");
  append_arg(cmd, sizeof cmd, "-w");
  append_arg(cmd, sizeof cmd, "-Xclang");
  append_arg(cmd, sizeof cmd, "-ast-dump=json");
  append_arg(cmd, sizeof cmd, "-Xclang");
  append_arg(cmd, sizeof cmd, "-ast-dump-filter=__nullc_y");
  if (bits) { append_arg(cmd, sizeof cmd, "-Xclang"); append_arg(cmd, sizeof cmd, "-fdump-record-layouts-simple"); }
  append_arg(cmd, sizeof cmd, dir);
  for (int i = 0; i < nfw_dirs; i++) append_arg(cmd, sizeof cmd, fw_dirs[i]);
  if (cflags) { size_t n = strlen(cmd); snprintf(cmd + n, sizeof cmd - n, " %s", cflags); }
  char* jfile = temp_path(".json");
  char* efile = temp_path(".txt");
  clang_cached(cmd, cfile, jfile, efile);
  char* out = read_file(jfile);
  remove(cfile); remove(jfile); remove(efile);
  free(jfile); free(efile);

  // record layout dumps first (bit offsets, by type name), then the JSON of the enum probes
  struct dump_t { char* name; long long* offs; int n; };
  struct dump_t* dumps = NULL;
  int ndumps = 0, capdumps = 0;
  size_t len = out ? strlen(out) : 0;
  struct jreader_t r = { out ? out : "", 0, len };
  while (r.pos < len) {
    const char* at = out + r.pos;
    if (strncmp(at, "*** Dumping AST Record Layout", 29) == 0) {
      const char* ty = strstr(at, "\nType: ");
      const char* fo = strstr(at, "FieldOffsets: [");
      const char* endb = strstr(at, "]>");
      if (!ty || !fo || !endb || fo > endb) break;
      ty += 7;
      const char* tye = strchr(ty, '\n');
      if (ndumps == capdumps) { capdumps = capdumps ? capdumps * 2 : 64; dumps = realloc(dumps, capdumps * sizeof *dumps); }
      struct dump_t* dd = &dumps[ndumps++];
      dd->name = fmt_msg("%.*s", (int)(tye - ty), ty);
      dd->n = 0;
      dd->offs = NULL;
      int capo = 0;
      for (const char* c = fo + 15; c < endb; ) {
        while (c < endb && (*c == ' ' || *c == ',')) c++;
        if (c >= endb) break;
        if (dd->n == capo) { capo = capo ? capo * 2 : 8; dd->offs = realloc(dd->offs, capo * sizeof(long long)); }
        dd->offs[dd->n++] = strtoll(c, (char**)&c, 10);
      }
      r.pos = (size_t)(endb - out) + 2;
      continue;
    }
    if (*at == '{') {
      struct json_t* d = json_value(&r);
      const char* nm = jstr(d, "name");
      struct json_t* ce = c_probe_first(d, "ConstantExpr");
      const char* val = jstr(ce, "value");
      if (!nm || !val || strncmp(nm, "__nullc_y", 9) != 0 || c_probe_first(d, "RecoveryExpr")) continue;
      char* us;
      long i = strtol(nm + 9, &us, 10);
      if (i < 0 || i >= nlay_es || *us != '_') continue;
      struct lay_e_t* e = &lay_es[i];
      long long v = strtoll(val, NULL, 10);
      if (us[1] == 's') { e->size = v; e->got_size = 1; }
      else if (us[1] == 'a') { e->align = v; e->got_align = 1; }
      else if (us[1] == 'b') { e->base = v; e->got_base = 1; }
      else if (us[1] == 'f') { long k = atol(us + 2); if (k >= 0 && k < e->nf) { e->fs[k].off = v; e->fs[k].got = 1; } }
      continue;
    }
    const char* nl = strchr(at, '\n');
    if (!nl) break;
    r.pos = (size_t)(nl - out) + 1;
  }

  // fill the types in
  for (int i = 0; i < nlay_es; i++) {
    struct lay_e_t* e = &lay_es[i];
    struct type_t* st = e->st;
    if (!e->got_size || !e->got_align || (e->top != i && !e->got_base) || e->size <= 0) {
      st->complete = 0; st->nfields = 0; st->size = 0; st->align = 1;
      continue;
    }
    struct dump_t* dd = NULL;
    for (int k = 0; k < ndumps && e->top == i; k++) if (strcmp(dumps[k].name, st->cspell) == 0) dd = &dumps[k];
    st->size = (int)e->size;
    st->align = (int)e->align;
    st->fields = malloc(sizeof(struct field_t) * (e->nf ? e->nf : 1));
    st->nfields = 0;
    for (int k = 0; k < e->nf; k++) {
      struct lay_f_t* lf = &e->fs[k];
      struct field_t fd = lf->f;
      if (lf->bitw) {
        if (!dd || lf->didx >= dd->n) continue;
        long long b = dd->offs[lf->didx];
        fd.offset = (int)(b / 8);
        fd.bit = (int)(b % 8);
        fd.width = lf->bitw;
        if (fd.offset + (fd.bit + fd.width + 7) / 8 > st->size) continue;
      } else {
        if (!lf->got) continue;
        fd.offset = (int)(lf->off - (e->top == i ? 0 : e->base));
        fd.bit = fd.width = 0;
        if (fd.offset < 0) continue;
      }
      st->fields[st->nfields++] = fd;
    }
    st->complete = 1;
  }
  // a field whose own struct clang couldn't lay out goes; so does one that doesn't fit
  for (int i = 0; i < nlay_es; i++) {
    struct type_t* st = lay_es[i].st;
    int n = 0;
    for (int k = 0; k < st->nfields; k++) {
      struct field_t* fd = &st->fields[k];
      struct type_t* b = fd->ty;
      while (b->kind == TY_ARRAY) b = b->base;
      if (b->kind == TY_STRUCT && !b->complete) continue;
      if (!fd->width && fd->offset + fd->ty->size > st->size) continue;
      st->fields[n++] = *fd;
    }
    if (st->nfields > 0) st->nfields = n;
  }
  for (int k = 0; k < ndumps; k++) { free(dumps[k].name); free(dumps[k].offs); }
  free(dumps);
  free(out);
}

// function-like macros from the imported headers
static char** cmacros;
static int ncmacros, capcmacros;
static int is_cmacro_fn(const char* name, int len) {
  for (int i = ncmacros - 1; i >= 0; i--) if ((int)strlen(cmacros[i]) == len && strncmp(cmacros[i], name, len) == 0) return 1;
  return 0;
}

static void import_c_header(struct parser_t* p, const char* header, int spos, int send) {
  char* cfile = temp_path(".c");
  char* jfile = temp_path(".json");
  char* mfile = temp_path(".txt");
  FILE* f = fopen(cfile, "wb");
  if (!f) report_at(spos, send, NULL, "cannot write a temporary file for '%s'", header);
  fprintf(f, "#include \"%s\"\n", header);
  fclose(f);

  // the importing file's folder is searched first, then the usual system folders
  char dir[4096];
  int slash = last_slash(p->cur_path);
  if (slash >= 0) snprintf(dir, sizeof dir, "-I%.*s", slash, p->cur_path);
  else snprintf(dir, sizeof dir, "-I.");
  {
    // the C helpers include each header once, by its real path, however many files import it and however it's spelled
    char full[4096], real[4096];
    const char* key = header;
    int absolute = header[0] == '/' || header[0] == '\\' || (header[0] && header[1] == ':');
    if (absolute || slash < 0) snprintf(full, sizeof full, "%s", header);
    else snprintf(full, sizeof full, "%.*s/%s", slash, p->cur_path, header);
#ifdef _WIN32
    FILE* probe = fopen(full, "rb");
    if (probe) { fclose(probe); if (_fullpath(real, full, sizeof real)) key = real; }
#else
    if (realpath(full, real)) key = real;
#endif
    int seen = 0;
    for (int i = 0; i < nwrap_headers; i++) if (strcmp(wrap_headers[i], key) == 0) seen = 1;
    if (!seen && nwrap_headers < MAX_IMPORTS) {
      wrap_headers[nwrap_headers] = strdup(key);
      wrap_dirs[nwrap_headers] = strdup(dir);
      nwrap_headers++;
    }
  }

  const char* cc = getenv("NULLC_CC");
  char cmd[16384];
  const char* cflags = c_flags();   // e.g. -I/opt/homebrew/include for libraries

  // 1. the declarations, as JSON
  snprintf(cmd, sizeof cmd, "%s", cc ? cc : "clang");
  append_arg(cmd, sizeof cmd, "-x");
  append_arg(cmd, sizeof cmd, "c");
  append_arg(cmd, sizeof cmd, "-fsyntax-only");
  append_arg(cmd, sizeof cmd, "-Xclang");
  append_arg(cmd, sizeof cmd, "-ast-dump=json");
  append_arg(cmd, sizeof cmd, dir);
  for (int i = 0; i < nfw_dirs; i++) append_arg(cmd, sizeof cmd, fw_dirs[i]);
  if (cflags) { size_t n = strlen(cmd); snprintf(cmd + n, sizeof cmd - n, " %s", cflags); }
  append_arg(cmd, sizeof cmd, cfile);
  { size_t n = strlen(cmd); snprintf(cmd + n, sizeof cmd - n, " > "); }
  append_arg(cmd, sizeof cmd, jfile);
#ifdef _WIN32
  { size_t n = strlen(cmd); snprintf(cmd + n, sizeof cmd - n, " 2> NUL"); }
#else
  { size_t n = strlen(cmd); snprintf(cmd + n, sizeof cmd - n, " 2> /dev/null"); }
#endif
  int rc = run_command(cmd);
  char* json = rc == 0 ? read_file(jfile) : NULL;
  if (!json) {
    remove(cfile); remove(jfile);
    report_at(spos, send, "check the name, or point clang at its folder with NULLC_CFLAGS=-I/path/to/include",
              "cannot read the C header '%s'", header);
  }

  // 2. the #define list
  snprintf(cmd, sizeof cmd, "%s", cc ? cc : "clang");
  append_arg(cmd, sizeof cmd, "-x");
  append_arg(cmd, sizeof cmd, "c");
  append_arg(cmd, sizeof cmd, "-E");
  append_arg(cmd, sizeof cmd, "-dM");
  append_arg(cmd, sizeof cmd, dir);
  for (int i = 0; i < nfw_dirs; i++) append_arg(cmd, sizeof cmd, fw_dirs[i]);
  if (cflags) { size_t n = strlen(cmd); snprintf(cmd + n, sizeof cmd - n, " %s", cflags); }
  append_arg(cmd, sizeof cmd, cfile);
  { size_t n = strlen(cmd); snprintf(cmd + n, sizeof cmd - n, " > "); }
  append_arg(cmd, sizeof cmd, mfile);
  char* macros = run_command(cmd) == 0 ? read_file(mfile) : NULL;
  remove(cfile); remove(jfile); remove(mfile);

  struct jreader_t r = { json, 0, strlen(json) };
  struct json_t* root = json_value(&r);
  struct json_t* decls = jget(root, "inner");
  // types first; then clang lays the structs out; then the functions and variables that use them
  int first_rec = nlay_recs;
  for (int i = 0; decls && i < decls->n; i++) {
    struct json_t* d = decls->items[i];
    const char* k = jstr(d, "kind");
    if (!k || jtrue(d, "isImplicit")) continue;
    if (strcmp(k, "RecordDecl") == 0) c_struct(p, d, NULL, NULL);
    else if (strcmp(k, "TypedefDecl") == 0) c_typedef(p, d);
    else if (strcmp(k, "EnumDecl") == 0) c_enum(p, d);
  }
  if (!getenv("NULLC_NO_CLANG_LAYOUT")) c_layouts(p, first_rec, header, cfile, cc, dir, cflags);
  else for (int i = first_rec; i < nlay_recs; i++) if (lay_recs[i].st->nfields < 0) lay_recs[i].st->nfields = 0;
  for (int i = 0; decls && i < decls->n; i++) {
    struct json_t* d = decls->items[i];
    const char* k = jstr(d, "kind");
    if (!k || jtrue(d, "isImplicit")) continue;
    if (strcmp(k, "FunctionDecl") == 0) c_function(p, d);
    else if (strcmp(k, "VarDecl") == 0) c_variable(p, d);
  }
  if (macros) c_macros(p, macros);
  if (macros && !getenv("NULLC_NO_MACRO_PROBES")) c_macro_probes(p, macros, cfile, header, cc, dir, cflags);
  for (const char* line = macros; line && *line; ) {   // function-like macros, typed later at each call
    const char* next = strchr(line, '\n');
    if (strncmp(line, "#define ", 8) == 0) {
      const char* nm = line + 8;
      const char* e = nm;
      while (my_isalnum(*e)) e++;
      if (*e == '(' && e > nm && nm[0] != '_' && !is_cmacro_fn(nm, (int)(e - nm))) {
        if (ncmacros == capcmacros) { capcmacros = capcmacros ? capcmacros * 2 : 256; cmacros = realloc(cmacros, capcmacros * sizeof(char*)); }
        cmacros[ncmacros++] = fmt_msg("%.*s", (int)(e - nm), nm);
      }
    }
    line = next ? next + 1 : NULL;
  }

  // NULLC_IMPORT_REPORT=file: what this header gave nullC, and what it couldn't (for measuring coverage)
  const char* rep = getenv("NULLC_IMPORT_REPORT");
  FILE* rf = rep ? fopen(rep, "a") : NULL;
  if (rf) {
    for (int i = 0; decls && i < decls->n; i++) {
      struct json_t* d = decls->items[i];
      const char* k = jstr(d, "kind");
      const char* nm = jstr(d, "name");
      if (!k || !nm || !*nm || jtrue(d, "isImplicit")) continue;
      int nl = (int)strlen(nm);
      if (strcmp(k, "FunctionDecl") == 0) {
        const char* why = c_skip_reason(nm, nl);
        struct func_t* ff = find_func(p, nm, nl);
        fprintf(rf, "F %s %s\n", nm, ff ? "ok" : why ? why : "skip");
        struct json_t* pin = jget(d, "inner");
        for (int k = 0, pi = 0; ff && !ff->wrap && pin && k < pin->n; k++) {
          const char* pk = jstr(pin->items[k], "kind");
          if (!pk || strcmp(pk, "ParmVarDecl") != 0) continue;
          const char* q = jstr(jget(pin->items[k], "type"), "desugaredQualType");
          if (!q) q = jstr(jget(pin->items[k], "type"), "qualType");
          if (q && strstr(q, "(*)") && pi < ff->nparams)
            fprintf(rf, "FP %s %s %s\n", nm, is_fnptr(ff->params[pi]) ? "typed" : "void", q);
          pi++;
        }
      } else if (strcmp(k, "VarDecl") == 0) {
        fprintf(rf, "V %s %s\n", nm, find_global(p, nm, nl) ? "ok" : "skip");
      } else if (strcmp(k, "RecordDecl") == 0 && jtrue(d, "completeDefinition")) {
        struct type_t* t = find_named_type(p, nm, nl);
        fprintf(rf, "S %s %s\n", nm, t && t->complete ? "ok" : "opaque");
      }
    }
    const char* line = macros;
    while (line && *line) {
      const char* next = strchr(line, '\n');
      int ll = next ? (int)(next - line) : (int)strlen(line);
      if (ll > 8 && strncmp(line, "#define ", 8) == 0) {
        const char* nm = line + 8;
        const char* e = nm;
        while (my_isalnum(*e)) e++;
        int nl = (int)(e - nm);
        if (nl > 0 && nm[0] != '_') {
          if (*e == '(') fprintf(rf, "FM %.*s skip\n", nl, nm);
          else if (*e == ' ') {
            int ok = find_const(p, nm, nl) || find_global(p, nm, nl) || find_func(p, nm, nl) || find_named_type(p, nm, nl);
            fprintf(rf, "M %.*s %s\n", nl, nm, ok ? "ok" : "skip");
            struct func_t* g = find_func(p, nm, nl);
            struct var_t* gv = find_global(p, nm, nl);
            if (g && g->getter) fprintf(rf, "G %.*s %d %s\n", nl, nm, g->getter, type_name(g->getter == 2 ? g->ret->base : g->ret));
            else if (g && g->alias) fprintf(rf, "A %.*s %d\n", nl, nm, g->nparams);
            else if (gv) fprintf(rf, "GV %.*s %s\n", nl, nm, type_name(gv->ty));
            else if (find_const(p, nm, nl)) fprintf(rf, "C %.*s %s\n", nl, nm, find_const(p, nm, nl)->is_float ? "f" : "i");
          }
        }
      }
      line = next ? next + 1 : NULL;
    }
    fclose(rf);
  }
}

//==== a cache for clang's answers =======================================================
// asking clang about macros costs a header parse each time. The answers only change when a header does, so
// they are kept in ~/.cache/nullc (NULLC_CACHE=dir to move it, NULLC_CACHE=off to turn it off), each with
// the list of every file clang read and its time and size: a changed header means asking again.

static unsigned long long fnv(unsigned long long h, const char* s, size_t n) {
  for (size_t i = 0; i < n; i++) { h ^= (unsigned char)s[i]; h *= 1099511628211ULL; }
  return h;
}

static const char* cache_dir(void) {
  static int done = 0;
  static char dir[4096];
  if (done) return dir[0] ? dir : NULL;
  done = 1;
  const char* e = getenv("NULLC_CACHE");
  if (e && strcmp(e, "off") == 0) return NULL;
  if (e && *e) snprintf(dir, sizeof dir, "%s", e);
  else {
#ifdef _WIN32
    const char* base = getenv("LOCALAPPDATA");
    if (!base) return NULL;
    snprintf(dir, sizeof dir, "%s\\nullc", base);
#else
    const char* xdg = getenv("XDG_CACHE_HOME");
    const char* home = getenv("HOME");
    if (xdg && *xdg) snprintf(dir, sizeof dir, "%s/nullc", xdg);
    else if (home && *home) snprintf(dir, sizeof dir, "%s/.cache/nullc", home);
    else return NULL;
#endif
  }
  // make it (and its parent, for ~/.cache)
  char tmp[4096];
  snprintf(tmp, sizeof tmp, "%s", dir);
  for (char* c = tmp + 1; *c; c++) {
    if (*c == '/' || *c == '\\') {
      char k = *c; *c = '\0';
#ifdef _WIN32
      _mkdir(tmp);
#else
      mkdir(tmp, 0755);
#endif
      *c = k;
    }
  }
#ifdef _WIN32
  _mkdir(tmp);
#else
  mkdir(tmp, 0755);
#endif
  struct stat st;
  if (stat(dir, &st) != 0) { dir[0] = '\0'; return NULL; }
  return dir;
}

static int file_sig(const char* path, long long* mtime, long long* size) {
  struct stat st;
  if (stat(path, &st) != 0) return 0;
  *mtime = (long long)st.st_mtime;
  *size = (long long)st.st_size;
  return 1;
}

static int copy_file(const char* from, const char* to) {
  FILE* a = fopen(from, "rb");
  if (!a) return 0;
  FILE* b = fopen(to, "wb");
  if (!b) { fclose(a); return 0; }
  char buf[65536];
  size_t n;
  while ((n = fread(buf, 1, sizeof buf, a)) > 0) fwrite(buf, 1, n, b);
  fclose(a);
  return fclose(b) == 0;
}

// is every file this answer came from unchanged?
static int cache_deps_ok(const char* depfile) {
  FILE* f = fopen(depfile, "rb");
  if (!f) return 0;
  char line[8192];
  int ok = 1;
  while (ok && fgets(line, sizeof line, f)) {
    long long mt, sz, mt2, sz2;
    int at = 0;
    if (sscanf(line, "%lld %lld %n", &mt, &sz, &at) != 2 || at == 0) { ok = 0; break; }
    char* path = line + at;
    size_t n = strlen(path);
    while (n > 0 && (path[n - 1] == '\n' || path[n - 1] == '\r')) path[--n] = '\0';
    if (!file_sig(path, &mt2, &sz2) || mt != mt2 || sz != sz2) ok = 0;
  }
  fclose(f);
  return ok;
}

// clang's make-style dependency list -> "mtime size path" lines
static void cache_write_deps(const char* dfile, const char* out, const char* skip) {
  char* d = read_file(dfile);
  if (!d) return;
  FILE* f = fopen(out, "wb");
  if (!f) { free(d); return; }
  char* s = strchr(d, ':');   // after "target:"
  s = s ? s + 1 : d;
  char path[4096];
  while (*s) {
    while (*s == ' ' || *s == '\t' || *s == '\n' || *s == '\r' || (*s == '\\' && (s[1] == '\n' || s[1] == '\r'))) s++;
    if (!*s) break;
    int n = 0;
    while (*s && *s != ' ' && *s != '\t' && *s != '\n' && *s != '\r' && n < (int)sizeof path - 1) {
      if (*s == '\\' && s[1] == ' ') { path[n++] = ' '; s += 2; continue; }
      if (*s == '\\' && (s[1] == '\n' || s[1] == '\r')) break;
      path[n++] = *s++;
    }
    path[n] = '\0';
    long long mt, sz;
    if (n && strcmp(path, skip) != 0 && file_sig(path, &mt, &sz)) fprintf(f, "%lld %lld %s\n", mt, sz, path);
    while (*s && *s != ' ' && *s != '\t' && *s != '\n' && *s != '\r') s++;
  }
  fclose(f);
  free(d);
}

// now and then, forget answers nobody asked for in two weeks
static void cache_prune(const char* dir) {
#ifndef _WIN32
  char stamp[4200];
  snprintf(stamp, sizeof stamp, "%s/last-prune", dir);
  long long mt, sz;
  time_t now = time(NULL);
  if (file_sig(stamp, &mt, &sz) && now - mt < 24 * 3600) return;
  FILE* f = fopen(stamp, "wb");
  if (f) fclose(f);
  DIR* d = opendir(dir);
  if (!d) return;
  struct dirent* e;
  while ((e = readdir(d))) {
    if (e->d_name[0] == '.' || strcmp(e->d_name, "last-prune") == 0) continue;
    char path[4400];
    snprintf(path, sizeof path, "%s/%s", dir, e->d_name);
    struct stat st;
    if (stat(path, &st) == 0 && now - st.st_atime > 14 * 24 * 3600 && now - st.st_mtime > 14 * 24 * 3600) remove(path);
  }
  closedir(d);
#else
  (void)dir;
#endif
}

// run 'base src > out 2> err' through the cache; returns clang's exit code
static int clang_cached(const char* base, const char* src, const char* out, const char* err) {
  const char* dir = cache_dir();
  char* text = read_file(src);
  unsigned long long h = 14695981039346656037ULL;
  h = fnv(h, "nullc-cache-1\n", 14);
  h = fnv(h, base, strlen(base));
  if (text) h = fnv(h, text, strlen(text));
  free(text);
  char co[4200], ce[4200], cd[4200], cr[4200];
  if (dir) {
    snprintf(co, sizeof co, "%s/%016llx.out", dir, h);
    snprintf(ce, sizeof ce, "%s/%016llx.err", dir, h);
    snprintf(cd, sizeof cd, "%s/%016llx.dep", dir, h);
    snprintf(cr, sizeof cr, "%s/%016llx.rc", dir, h);
    char* rc = read_file(cr);
    if (rc && cache_deps_ok(cd) && copy_file(co, out) && copy_file(ce, err)) { int r = atoi(rc); free(rc); return r; }
    free(rc);
  }
  char cmd[32768];
  char* dfile = dir ? temp_path(".d") : NULL;
  snprintf(cmd, sizeof cmd, "%s", base);
  if (dfile) { append_arg(cmd, sizeof cmd, "-MD"); append_arg(cmd, sizeof cmd, "-MF"); append_arg(cmd, sizeof cmd, dfile); }
  append_arg(cmd, sizeof cmd, src);
  { size_t n = strlen(cmd); snprintf(cmd + n, sizeof cmd - n, " > "); }
  append_arg(cmd, sizeof cmd, out);
  { size_t n = strlen(cmd); snprintf(cmd + n, sizeof cmd - n, " 2> "); }
  append_arg(cmd, sizeof cmd, err);
  int r = run_command(cmd);
  if (dfile) {
    cache_prune(dir);
    // a unique temp name per write, then rename: two nullc runs at once never see half a file
    char tmp[4300];
    snprintf(tmp, sizeof tmp, "%s.%d", cd, (int)getpid());   // (getpid is _getpid on Windows)
    cache_write_deps(dfile, tmp, src);
    remove(dfile);
    if (copy_file(out, co) && copy_file(err, ce)) {
      rename(tmp, cd);
      FILE* f = fopen(cr, "wb");
      if (f) { fprintf(f, "%d\n", r); fclose(f); }
    } else remove(tmp);
  }
  return r;
}

//==== C function-like macros ============================================================
// MIN(a, b) has no type until it's used. At each call nullC knows the argument types, so it asks clang what
// MIN(int, double) gives, then calls a small generated C helper: double __nullc_w_MIN__m0(int a0, double a1)
// { return MIN(a0, a1); }. With only number arguments and an integer result it becomes a constant instead.

// a nullC type as C writes it, for the generated C; 0 if C can't name it
static int c_spell(struct type_t* t, char* b, int cap) {
  int n = 0;
  if (t == ty_bool) n = snprintf(b, cap, "_Bool");
  else if (t->kind == TY_INT) {
    const char* nm = t->size == 1 ? (t->is_signed ? "signed char" : "unsigned char") :
                     t->size == 2 ? (t->is_signed ? "short" : "unsigned short") :
                     t->size == 4 ? (t->is_signed ? "int" : "unsigned int") : (t->is_signed ? "long long" : "unsigned long long");
    n = snprintf(b, cap, "%s", nm);
  }
  else if (t->kind == TY_FLOAT) n = snprintf(b, cap, "%s", t->size == 4 ? "float" : "double");
  else if (t->kind == TY_VOID) n = snprintf(b, cap, "void");
  else if (t->kind == TY_STRUCT) { if (!t->cspell) return 0; n = snprintf(b, cap, "%s", t->cspell); }
  else if (t->kind == TY_ARRAY) {
    char e[512];
    if (!c_spell(t->base, e, sizeof e)) return 0;
    n = snprintf(b, cap, "__typeof__(%s[%d])", e, t->arr_len);
  }
  else if (t->kind == TY_PTR && t->base->kind == TY_FUNC) {
    struct type_t* ft = t->base;
    char r[512];
    if (!c_spell(ft->base, r, sizeof r)) return 0;
    n = snprintf(b, cap, "__typeof__(%s (*)(", r);
    for (int i = 0; i < ft->nparams && n < cap; i++) {
      char a[512];
      if (!c_spell(ft->params[i], a, sizeof a)) return 0;
      n += snprintf(b + n, cap - n, "%s%s", i ? ", " : "", a);
    }
    if (n < cap) n += snprintf(b + n, cap - n, "%s))", ft->variadic ? (ft->nparams ? ", ..." : "...") : (ft->nparams ? "" : "void"));
  }
  else if (t->kind == TY_PTR) {
    if (t->base->kind == TY_INT && t->base->size == 1 && t->base != ty_bool) n = snprintf(b, cap, "char*");   // strings
    else {
      char bb[512];
      if (!c_spell(t->base, bb, sizeof bb)) return 0;
      n = snprintf(b, cap, "%s*", bb);
    }
  }
  else return 0;
  return n > 0 && n < cap;
}

struct cmacro_use_t { char* key; int func; int is_const; long long val; struct type_t* cty; int rawmask; };
static struct cmacro_use_t* cmacro_uses;
static int ncmacro_uses, capcmacro_uses;

static void cm_cat(char* b, int cap, const char* f, ...) {
  int n = (int)strlen(b);
  va_list ap;
  va_start(ap, f);
  vsnprintf(b + n, cap - n, f, ap);
  va_end(ap);
}

static char* cm_run(const char* file, const char* json_out, const char* err_out) {
  const char* cc = getenv("NULLC_CC");
  const char* cflags = c_flags();
  char cmd[16384];
  snprintf(cmd, sizeof cmd, "%s", cc ? cc : "clang");
  append_arg(cmd, sizeof cmd, "-x");
  append_arg(cmd, sizeof cmd, "c");
  append_arg(cmd, sizeof cmd, "-fsyntax-only");
  append_arg(cmd, sizeof cmd, "-Wno-everything");
  if (json_out) {
    append_arg(cmd, sizeof cmd, "-Xclang");
    append_arg(cmd, sizeof cmd, "-ast-dump=json");
    append_arg(cmd, sizeof cmd, "-Xclang");
    append_arg(cmd, sizeof cmd, "-ast-dump-filter=__nullc_p");
  }
  for (int i = 0; i < nwrap_headers; i++) append_arg(cmd, sizeof cmd, wrap_dirs[i]);
  for (int i = 0; i < nfw_dirs; i++) append_arg(cmd, sizeof cmd, fw_dirs[i]);
  if (cflags) cm_cat(cmd, sizeof cmd, " %s", cflags);
  char* jf = json_out ? NULL : temp_path(".json");
  int rc = clang_cached(cmd, file, json_out ? json_out : jf, err_out);
  if (jf) { remove(jf); free(jf); }
  if (!json_out) return rc == 0 ? strdup("ok") : NULL;
  return read_file(json_out);
}

// clang's first error, as one line
static char* cm_first_error(const char* err_file) {
  char* e = read_file(err_file);
  if (!e) return NULL;
  char* at = strstr(e, "error: ");
  if (!at) { free(e); return NULL; }
  at += 7;
  char* nl = strchr(at, '\n');
  if (nl) *nl = '\0';
  char* r = strdup(at);
  free(e);
  return r;
}

struct cm_arg_t {
  int raw;                 // a type or an unknown word: goes into the C as text
  char text[1024];         // its C text (raw), or its C type (a value)
  char word[256];          // a value that is a single name: maybe it's really a field name, like offsetof(T, b)
  struct node_t* node;
  struct type_t* ty;
  int byref;               // a variable, field or array: the macro gets the real thing, through a pointer
  int lit; long long litv;
};

// the C pieces for one way of reading the arguments; bit i of rawmask = value argument i is taken as a word
struct cm_text_t { char key[8192], inv_probe[8192], inv_helper[8192], inv_lit[8192], plist_probe[8192], plist_helper[8192]; int nvals, all_lit; };

static void cm_build(struct cm_text_t* t, const char* name, int len, struct cm_arg_t* args, int nargs, int rawmask) {
  snprintf(t->key, sizeof t->key, "%.*s/%d(", len, name, rawmask);
  snprintf(t->inv_probe, sizeof t->inv_probe, "%.*s(", len, name);
  snprintf(t->inv_helper, sizeof t->inv_helper, "%.*s(", len, name);
  snprintf(t->inv_lit, sizeof t->inv_lit, "%.*s(", len, name);
  t->plist_probe[0] = t->plist_helper[0] = '\0';
  t->nvals = 0;
  t->all_lit = 1;
  for (int k = 0, vi = 0; k < nargs; k++) {
    const char* sep = k ? ", " : "";
    struct cm_arg_t* a = &args[k];
    int as_word = !a->raw && a->word[0] && (rawmask >> vi & 1);
    if (!a->raw) vi++;
    if (a->raw || as_word) {
      const char* txt = a->raw ? a->text : a->word;
      cm_cat(t->key, sizeof t->key, "%sR:%s", sep, txt);
      cm_cat(t->inv_probe, sizeof t->inv_probe, "%s%s", sep, txt);
      cm_cat(t->inv_helper, sizeof t->inv_helper, "%s%s", sep, txt);
      cm_cat(t->inv_lit, sizeof t->inv_lit, "%s%s", sep, txt);
      continue;
    }
    int i = t->nvals++;
    cm_cat(t->key, sizeof t->key, "%s%s%s", sep, a->byref ? "&" : "", a->text);
    if (a->byref) {   // FD_SET(fd, &set), getmaxyx(win, y, x): writes reach the nullC variable
      cm_cat(t->plist_probe, sizeof t->plist_probe, "%s%s* a%d", i ? ", " : "", a->text, i);
      cm_cat(t->plist_helper, sizeof t->plist_helper, "%s%s* a%d", i ? ", " : "", a->text, i);
      cm_cat(t->inv_probe, sizeof t->inv_probe, "%s(*a%d)", sep, i);
      cm_cat(t->inv_helper, sizeof t->inv_helper, "%s(*a%d)", sep, i);
      t->all_lit = 0;
      continue;
    }
    cm_cat(t->plist_probe, sizeof t->plist_probe, "%s%s const a%d", i ? ", " : "", a->text, i);
    if (a->ty->kind == TY_STRUCT) {
      cm_cat(t->plist_helper, sizeof t->plist_helper, "%s%s const* a%d", i ? ", " : "", a->text, i);
      cm_cat(t->inv_helper, sizeof t->inv_helper, "%s(*a%d)", sep, i);
    } else {
      cm_cat(t->plist_helper, sizeof t->plist_helper, "%s%s a%d", i ? ", " : "", a->text, i);
      cm_cat(t->inv_helper, sizeof t->inv_helper, "%sa%d", sep, i);
    }
    cm_cat(t->inv_probe, sizeof t->inv_probe, "%sa%d", sep, i);
    if (a->lit) cm_cat(t->inv_lit, sizeof t->inv_lit, "%s(%lld)", sep, a->litv);
    else t->all_lit = 0;
  }
  cm_cat(t->key, sizeof t->key, ")");
  if (t->all_lit) cm_cat(t->key, sizeof t->key, " = %s", t->inv_lit);   // constants: one per set of numbers
  cm_cat(t->inv_probe, sizeof t->inv_probe, ")");
  cm_cat(t->inv_helper, sizeof t->inv_helper, ")");
  cm_cat(t->inv_lit, sizeof t->inv_lit, ")");
}

// ask clang what this call is: 1 = it works (use filled in), 0 = not with these arguments (*why says why)
static int cm_probe(struct parser_t* p, struct cm_text_t* t, struct cmacro_use_t* use, const char* name, int len,
                    struct cm_arg_t* args, int nargs, int rawmask, int pos, int call_end, char** why) {
  char* cfile = temp_path(".c");
  char* jfile = temp_path(".json");
  char* efile = temp_path(".txt");
  FILE* f = fopen(cfile, "wb");
  if (!f) report_at(pos, call_end, NULL, "cannot write a temporary file");
  for (int i = 0; i < nwrap_headers; i++) fprintf(f, "#include \"%s\"\n", wrap_headers[i]);
  // no parens around the call: a macro whose body is { ... } must not turn into a GNU ({ statement expression })
  fprintf(f, "void __nullc_pf(%s) { __auto_type __v = %s; (void)__v; }\n", t->nvals ? t->plist_probe : "void", t->inv_probe);
  if (t->all_lit) fprintf(f, "enum { __nullc_pe = (%s) };\n", t->inv_lit);
  fclose(f);
  char* json = cm_run(cfile, jfile, efile);
  *why = cm_first_error(efile);
  struct json_t* pe = NULL;
  struct json_t* pv = NULL;
  struct jreader_t r = { json ? json : "", 0, json ? strlen(json) : 0 };
  for (;;) {
    json_ws(&r);
    if (r.pos >= r.len || r.s[r.pos] != '{') break;
    struct json_t* d = json_value(&r);
    const char* nm = jstr(d, "name");
    if (nm && strcmp(nm, "__nullc_pe") == 0) pe = d;
    if (nm && strcmp(nm, "__nullc_pf") == 0) pv = c_probe_var(d, "__v");
  }
  free(json);

  struct json_t* ce = c_probe_first(pe, "ConstantExpr");
  const char* val = jstr(ce, "value");
  char rt[600];
  struct type_t* ret = NULL;
  int is_void = 0, ok = 1;
  if (val && !c_probe_first(pe, "RecoveryExpr")) {
    use->is_const = 1;
    use->val = val[0] == '-' ? strtoll(val, NULL, 10) : (long long)strtoull(val, NULL, 10);
    struct type_t* ct = c_type_of(ce);
    if (ct && ct->kind == TY_INT && ct->size == 8) use->cty = ct;
  }
  else if (pv && !jtrue(pv, "isInvalid") && !c_probe_first(pv, "RecoveryExpr")) {
    ret = c_type_of(pv);
    const char* q = jstr(jget(pv, "type"), "qualType");
    if (!ret || !q || ret->kind == TY_VOID || (ret->kind == TY_STRUCT && !ret->complete) || strstr(q, "unnamed"))
      report_at(pos, call_end, NULL, "the C macro '%.*s' gives a '%s', which nullC can't hold", len, name, q ? q : "?");
    if (ret->kind == TY_ARRAY) ret = ptr_to(ret->base);
    char qq[512];
    snprintf(qq, sizeof qq, "%s", q);
    c_strip_qualifiers(qq);
    if (c_simple_spelling(qq)) snprintf(rt, sizeof rt, "%s", qq);
    else snprintf(rt, sizeof rt, "__typeof__(%s)", qq);
  }
  else {
    // not a value: maybe a statement, like do { ... } while (0)
    f = fopen(cfile, "wb");
    if (!f) report_at(pos, call_end, NULL, "cannot write a temporary file");
    for (int i = 0; i < nwrap_headers; i++) fprintf(f, "#include \"%s\"\n", wrap_headers[i]);
    fprintf(f, "void __nullc_ps(%s) { %s; }\n", t->nvals ? t->plist_probe : "void", t->inv_probe);
    fclose(f);
    char* sj = cm_run(cfile, jfile, efile);
    char* w2 = cm_first_error(efile);
    if (sj && !w2) {
      // g_return_if_fail(x) and friends would return from the C helper, not from your function: refuse them
      struct jreader_t sr = { sj, 0, strlen(sj) };
      json_ws(&sr);
      struct json_t* body = sr.pos < sr.len ? json_value(&sr) : NULL;
      // (a break inside the macro's own loop or do { } while (0) stays inside the macro: that's fine)
      int loops = c_probe_first(body, "ForStmt") || c_probe_first(body, "WhileStmt") || c_probe_first(body, "DoStmt") ||
                  c_probe_first(body, "SwitchStmt");
      const char* jump = c_probe_first(body, "ReturnStmt") ? "return" : c_probe_first(body, "GotoStmt") ? "goto" :
                         !loops && c_probe_first(body, "BreakStmt") ? "break" :
                         !loops && c_probe_first(body, "ContinueStmt") ? "continue" : NULL;
      if (jump) report_at(pos, call_end, fmt_msg("write it in nullC, e.g. if (!(x)) return;"),
                          "the C macro '%.*s' uses '%s' to leave the function it's written in, which nullC can't do through a C helper", len, name, jump);
      is_void = 1; ret = ty_void;
    }
    else { ok = 0; if (w2) *why = w2; }
    free(sj);
  }
  remove(cfile); remove(jfile); remove(efile);
  if (!ok) return 0;

  if (!use->is_const) {
    if (p->nfuncs == MAX_FUNCS) fail("too many functions");
    char b[16384];
    int n;
    char* fname = fmt_msg("%.*s__m%d", len, name, ncmacro_uses);
    int sret = ret->kind == TY_STRUCT;
    const char* pl = t->nvals ? t->plist_helper : "";
    if (is_void) n = snprintf(b, sizeof b, "void __nullc_w_%s(%s) { %s; }\n", fname, t->nvals ? pl : "void", t->inv_helper);
    else if (sret) n = snprintf(b, sizeof b, "void __nullc_w_%s(%s* r%s%s) { *r = %s; }\n", fname, rt, t->nvals ? ", " : "", pl, t->inv_helper);
    else n = snprintf(b, sizeof b, "%s __nullc_w_%s(%s) { return %s; }\n", rt, fname, t->nvals ? pl : "void", t->inv_helper);
    if (n >= (int)sizeof b) fail("this C macro call is too long");
    struct func_t* fn = &p->funcs[p->nfuncs++];
    memset(fn, 0, sizeof(*fn));
    fn->name = fname;
    fn->len = (int)strlen(fname);
    fn->ret = ret;
    for (int k = 0, vi = 0; k < nargs; k++) {
      if (args[k].raw) continue;
      int as_word = args[k].word[0] && (rawmask >> vi & 1);
      vi++;
      if (!as_word) fn->params[fn->nparams++] = args[k].byref ? ptr_to(args[k].ty) : args[k].ty;
    }
    fn->is_extern = 1;
    fn->wrap = 1;
    fn->sret = sret;
    fn->wrap_def = strdup(b);
    fn->src = err_src;
    fn->file = err_file;
    use->func = (int)(fn - p->funcs);
  }
  return 1;
}

static struct node_t* cmacro_call(struct parser_t* p, const char* name, int len, int pos, int end) {
  (void)end;
  advance(p);   // (
  struct cm_arg_t* args = calloc(32, sizeof(struct cm_arg_t));   // not static: MIN(a, MAX(b, c)) nests
  int nargs = 0, nvals = 0;
  while (p->curr.type != TOK_RPAREN) {
    if (nargs == 32) fail("too many args (max 32)");
    struct cm_arg_t* a = &args[nargs++];
    memset(a, 0, sizeof *a);
    if (is_type_start(p)) {   // offsetof(T, f), va_arg(ap, T): a type goes in as C text
      int tp = p->curr.pos;
      struct type_t* t = parse_type(p);
      t = parse_array_suffix(p, t);
      if (!c_spell(t, a->text, sizeof a->text)) report_at(tp, p->prev_end, NULL, "this type has no C name to pass to the C macro '%.*s'", len, name);
      a->raw = 1;
    }
    else if (p->curr.type == TOK_IDENT && (peek(p).type == TOK_COMMA || peek(p).type == TOK_RPAREN) &&
             !find_var(p, p->curr.name, p->curr.len) && !find_global(p, p->curr.name, p->curr.len) &&
             !find_const(p, p->curr.name, p->curr.len) && !find_func(p, p->curr.name, p->curr.len)) {
      // a word nullC doesn't know, like the field in offsetof(T, field): passed to C as written
      snprintf(a->text, sizeof a->text, "%.*s", p->curr.len, p->curr.name);
      a->raw = 1;
      advance(p);
    }
    else {
      int single = p->curr.type == TOK_IDENT && (peek(p).type == TOK_COMMA || peek(p).type == TOK_RPAREN);
      if (single) snprintf(a->word, sizeof a->word, "%.*s", p->curr.len, p->curr.name);
      struct node_t* e = parse_expr(p);
      if (e->ty->kind == TY_VOID) fail_at(e, NULL, "a void value can't be passed to a C macro");
      struct node_t* lv = NULL;
      if (e->type == NODE_ADDR && e->left && e->left->ty->kind == TY_ARRAY) lv = e->left;   // an array, not decayed
      else if (is_lvalue(e) && !(e->type == NODE_MEMBER && e->mwidth)) lv = e;
      if (lv) {
        struct node_t* addr = new_bin(lv, NULL, NODE_ADDR);
        addr->ty = ptr_to(lv->ty);
        addr->pos = e->pos; addr->end = e->end;
        a->byref = 1;
        e = addr;
      }
      struct type_t* t = a->byref ? lv->ty : e->ty;
      if (t->kind == TY_ARRAY && !a->byref) t = ptr_to(t->base);
      if (!c_spell(t, a->text, sizeof a->text)) {
        char* tn = type_name(t);
        report_at(e->pos, e->end, "pass a pointer, or a type that comes from C", "a '%s' has no C name to pass to the C macro '%.*s'", tn, len, name);
      }
      a->node = e;
      a->ty = t;
      if (e->type == NODE_NUM && !e->fixed && !e->big) { a->lit = 1; a->litv = e->num_val; }
      nvals++;
    }
    if (p->curr.type != TOK_COMMA) break;
    advance(p);
  }
  expect(p, TOK_RPAREN, "expected ')'");
  int call_end = p->prev_end;

  // the usual reading first; if C rejects it, names that are also nullC variables may really be field
  // names (offsetof(Color, b) while a variable b exists): try those as plain words
  int words = 0;
  for (int k = 0, vi = 0; k < nargs; k++) if (!args[k].raw) { if (args[k].word[0]) words |= 1 << vi; vi++; }
  struct cmacro_use_t* use = NULL;
  int rawmask = 0;
  static struct cm_text_t txt;
  char* why = NULL;
  for (int attempt = 0; attempt < 2 && !use; attempt++) {
    rawmask = attempt ? words : 0;
    if (attempt && !words) break;
    cm_build(&txt, name, len, args, nargs, rawmask);
    for (int i = 0; i < ncmacro_uses; i++) if (strcmp(cmacro_uses[i].key, txt.key) == 0) { use = &cmacro_uses[i]; break; }
    if (use) break;
    struct cmacro_use_t tmp;
    memset(&tmp, 0, sizeof tmp);
    tmp.func = -1;
    char* w = NULL;
    if (cm_probe(p, &txt, &tmp, name, len, args, nargs, rawmask, pos, call_end, &w)) {
      if (ncmacro_uses == capcmacro_uses) { capcmacro_uses = capcmacro_uses ? capcmacro_uses * 2 : 64; cmacro_uses = realloc(cmacro_uses, capcmacro_uses * sizeof *cmacro_uses); }
      tmp.key = strdup(txt.key);
      tmp.rawmask = rawmask;
      cmacro_uses[ncmacro_uses] = tmp;
      use = &cmacro_uses[ncmacro_uses++];
    } else if (!why) why = w;
  }
  if (!use) report_at(pos, call_end, why ? fmt_msg("clang says: %s", why) : NULL, "the C macro '%.*s' doesn't work with these arguments", len, name);

  if (use->is_const) {
    struct node_t* n = new_num(use->val);
    if (use->cty) n->ty = use->cty;
    n->pos = pos; n->end = call_end;
    return n;
  }
  // the value arguments the helper takes
  struct node_t* head = NULL;
  struct node_t* tail = NULL;
  int n = 0;
  for (int k = 0, vi = 0; k < nargs; k++) {
    if (args[k].raw) continue;
    int as_word = args[k].word[0] && (use->rawmask >> vi & 1);
    vi++;
    if (as_word) continue;
    struct node_t* a = args[k].node;
    a->next = NULL;
    if (!head) head = a; else tail->next = a;
    tail = a;
    n++;
  }
  struct func_t* fn = &p->funcs[use->func];
  struct node_t* call = make_call(p, fn->name, fn->len, head, n, pos);
  call->pos = pos; call->end = call_end;
  return call;
}

//==============================================================================================================//
//===============================================  LLVM EMITTER  ===============================================//
//==============================================================================================================//

static struct parser_t* ll_p;
static FILE* ll_out;

// everything the emitter writes goes through here, into the .ll file
static void out(const char* f, ...) {
  va_list ap;
  va_start(ap, f);
  vfprintf(ll_out, f, ap);
  va_end(ap);
}
static int ll_tmp = 0;
static int ll_lbl = 0;
static int ll_term = 0;
static char* ll_cur;
static struct type_t* ll_ret;

// string literals, printed at the end of the module
static const char* ll_strs[65536];
static int ll_strlens[65536];
static int ll_nstrs = 0;

// break / continue targets of the loops we are inside
static char* ll_break_to[256];
static char* ll_continue_to[256];
static int ll_nloops = 0;

static char* S(const char* f, ...) {
  char b[4096];
  va_list ap;
  va_start(ap, f);
  vsnprintf(b, sizeof b, f, ap);
  va_end(ap);
  return strdup(b);
}

static int is_aggregate(struct type_t* t) {
  return t->kind == TY_ARRAY || t->kind == TY_STRUCT;
}

static const char* lt(struct type_t* t) {
  if (t->kind == TY_PTR) return "ptr";
  if (t->kind == TY_VOID) return "void";
  if (t->kind == TY_FLOAT) return t->size == 4 ? "float" : "double";
  if (is_aggregate(t)) return S("[%d x i8]", t->size);
  if (t->size == 1) return "i8";
  if (t->size == 2) return "i16";
  if (t->size == 8) return "i64";
  return "i32";
}

static char* ll_new_tmp(void) {
  return S("%%t%d", ++ll_tmp);
}

static char* ll_new_label(void) {
  return S("L%d", ll_lbl++);
}

static void ll_start_block(char* name) {
  out("%s:\n", name);
  ll_cur = name;
  ll_term = 0;
}

// LLVM wants float constants as the exact bits of a double, in hex
static char* ll_fconst(double v, struct type_t* t) {
  if (t->size == 4) v = (double)(float)v;
  unsigned long long bits;
  memcpy(&bits, &v, sizeof bits);
  return S("0x%016llX", bits);
}

static char* ll_const(long long v, struct type_t* t) {
  if (t->kind == TY_PTR) return S("null");
  if (t->kind == TY_FLOAT) return ll_fconst((double)v, t);
  if (t == ty_bool) return S("%d", v != 0);
  if (t->size == 8) return S("%lld", v);
  int bits = t->size * 8;
  unsigned long long u = (unsigned long long)v & ((1ULL << bits) - 1);
  long long sv = (u >> (bits - 1)) ? (long long)u - (1LL << bits) : (long long)u;
  return S("%lld", sv);
}

static char* ll_conv(char* v, struct type_t* from, struct type_t* to) {
  if (from->kind == TY_FLOAT || to->kind == TY_FLOAT) {
    if (from->kind == TY_FLOAT && to == ty_bool) {
      char* c = ll_new_tmp();
      out("  %s = fcmp une %s %s, 0.0\n", c, lt(from), v);
      char* w = ll_new_tmp();
      out("  %s = zext i1 %s to i8\n", w, c);
      return w;
    }
    if (from->kind == TY_FLOAT && to->kind == TY_FLOAT) {
      if (from->size == to->size) return v;
      char* w = ll_new_tmp();
      out("  %s = %s %s %s to %s\n", w, from->size < to->size ? "fpext" : "fptrunc", lt(from), v, lt(to));
      return w;
    }
    char* w = ll_new_tmp();
    if (to->kind == TY_FLOAT) out("  %s = %s %s %s to %s\n", w, from->is_signed && from != ty_bool ? "sitofp" : "uitofp", lt(from), v, lt(to));
    else out("  %s = %s %s %s to %s\n", w, to->is_signed ? "fptosi" : "fptoui", lt(from), v, lt(to));
    return w;
  }

  if (to->kind == TY_PTR) {
    if (from->kind == TY_PTR) return v;
    char* x = v;
    if (from->size < 8) {
      x = ll_new_tmp();
      out("  %s = %s %s %s to i64\n", x, from->is_signed ? "sext" : "zext", lt(from), v);
    }
    char* w = ll_new_tmp();
    out("  %s = inttoptr i64 %s to ptr\n", w, x);
    return w;
  }

  if (to == ty_bool && from != ty_bool) {
    char* c = ll_new_tmp();
    if (from->kind == TY_PTR) out("  %s = icmp ne ptr %s, null\n", c, v);
    else                      out("  %s = icmp ne %s %s, 0\n", c, lt(from), v);
    char* w = ll_new_tmp();
    out("  %s = zext i1 %s to i8\n", w, c);
    return w;
  }

  if (from->kind == TY_PTR) {
    char* w = ll_new_tmp();
    out("  %s = ptrtoint ptr %s to %s\n", w, v, lt(to));
    return w;
  }

  if (from->size == to->size) return v;

  char* w = ll_new_tmp();
  if (from->size > to->size) out("  %s = trunc %s %s to %s\n", w, lt(from), v, lt(to));
  else out("  %s = %s %s %s to %s\n", w, from->is_signed ? "sext" : "zext", lt(from), v, lt(to));
  return w;
}

static char* ll_expr(struct node_t* n);

static char* ll_val(struct node_t* n, struct type_t* want) {
  if (n->type == NODE_FNUM) {
    if (want->kind == TY_FLOAT) return ll_fconst(n->fnum, want);
    return ll_conv(ll_fconst(n->fnum, ty_f64), ty_f64, want);
  }
  if (n->type == NODE_NUM) {
    if (n->big && want->kind == TY_FLOAT) return ll_fconst((double)(unsigned long long)n->num_val, want);
    if (want->kind == TY_PTR && n->num_val != 0) {
      char* w = ll_new_tmp();
      out("  %s = inttoptr i64 %lld to ptr\n", w, n->num_val);
      return w;
    }
    return ll_const(n->num_val, want);
  }
  return ll_conv(ll_expr(n), n->ty, want);
}

static char* ll_cond(struct node_t* n) {
  char* v = ll_expr(n);
  char* c = ll_new_tmp();
  if (n->ty->kind == TY_PTR)        out("  %s = icmp ne ptr %s, null\n", c, v);
  else if (n->ty->kind == TY_FLOAT) out("  %s = fcmp une %s %s, 0.0\n", c, lt(n->ty), v);
  else                              out("  %s = icmp ne %s %s, 0\n", c, lt(n->ty), v);
  return c;
}

static char* ll_bool(char* i1) {
  char* w = ll_new_tmp();
  out("  %s = zext i1 %s to i8\n", w, i1);
  return w;
}

// the address of something you can assign to
static char* ll_string(const char* s, int len);

static char* ll_call(struct node_t* n);

// -debug: stop with the file and line if the pointer v is null
static void ll_null_check(char* v, const char* where) {
  char* c = ll_new_tmp();
  char* bad = ll_new_label();
  char* ok = ll_new_label();
  out("  %s = icmp eq ptr %s, null\n", c, v);
  out("  br i1 %s, label %%%s, label %%%s\n", c, bad, ok);
  ll_start_block(bad);
  char* msg = fmt_msg("%s: null pointer used here", where);
  out("  call void @nullc.fail(ptr %s)\n  unreachable\n", ll_string(msg, (int)strlen(msg)));
  ll_start_block(ok);
}

static char* ll_addr(struct node_t* n) {
  switch (n->type) {
    case NODE_CALL:   // GetMousePosition().x, or passing it on to another helper
      if (n->cfunc->sret) { ll_call(n); return S("%%l%d", -n->sret_off); }
      fprintf(stderr, "nullc fatal error: not an address\n");
      exit(1);
    case NODE_VAR:  return S("%%l%d", -n->offset);
    case NODE_GVAR: return S("@%.*s", n->glen, n->gname);
    case NODE_DEREF: {
      struct node_t* pl = n->left;
      // p[i] is *(p + i): check p itself, since p + i is not null even when p is
      if (opt_debug && n->where && (pl->type == NODE_ADD || pl->type == NODE_SUB)
          && pl->ty->kind == TY_PTR && pl->right->ty->kind != TY_PTR) {
        char* base = ll_val(pl->left, pl->left->ty);
        if (!is_nonnull(pl->left)) ll_null_check(base, n->where);
        char* off = ll_val(pl->right, ty_i64);
        if (pl->type == NODE_SUB) {
          char* neg = ll_new_tmp();
          out("  %s = sub i64 0, %s\n", neg, off);
          off = neg;
        }
        char* t = ll_new_tmp();
        out("  %s = getelementptr i8, ptr %s, i64 %s\n", t, base, off);
        return t;
      }
      char* v = ll_val(pl, pl->ty);
      if (opt_debug && n->where && !is_nonnull(pl)) ll_null_check(v, n->where);   // -debug: stop with the line instead of crashing
      return v;
    }
    case NODE_MEMBER: {
      char* base = ll_addr(n->mbase);
      if (n->moffset == 0) return base;
      char* t = ll_new_tmp();
      out("  %s = getelementptr i8, ptr %s, i64 %d\n", t, base, n->moffset);
      return t;
    }
    default:
      fprintf(stderr, "nullc fatal error: not an address\n");
      exit(1);
  }
}

static char* ll_string(const char* s, int len) {
  if (ll_nstrs == 65536) { fprintf(stderr, "nullc: too many strings\n"); exit(1); }
  ll_strs[ll_nstrs] = s;
  ll_strlens[ll_nstrs] = len;
  return S("@.str.%d", ll_nstrs++);
}

// the typed LLVM spelling of an array ([3 x i32]); nullC normally treats arrays as plain bytes
static char* ll_array_type(struct type_t* t) {
  if (t->kind != TY_ARRAY) return S("%s", lt(t));
  return S("[%d x %s]", t->arr_len, ll_array_type(t->base));
}

// a constant for a global array with values: [3 x i32] [i32 1, i32 2, i32 0]
static char* ll_const_array(struct type_t* t, struct node_t** vals, int* k) {
  if (t->kind != TY_ARRAY) {
    struct node_t* v = vals[(*k)++];
    if (!v) return t->kind == TY_FLOAT ? ll_fconst(0.0, t) : ll_const(0, t);
    if (v->type == NODE_STR) return ll_string(v->str, v->slen);
    if (t->kind == TY_FLOAT) return ll_fconst(v->type == NODE_FNUM ? v->fnum : (double)v->num_val, t);
    return ll_const(v->num_val, t);
  }
  size_t cap = 64, n = 0;
  char* b = malloc(cap);
  b[n++] = '[';
  for (int i = 0; i < t->arr_len; i++) {
    char* item = ll_const_array(t->base, vals, k);
    char* elem = S("%s%s %s", i ? ", " : "", ll_array_type(t->base), item);
    size_t m = strlen(elem);
    while (n + m + 2 > cap) { cap *= 2; b = realloc(b, cap); }
    memcpy(b + n, elem, m);
    n += m;
  }
  b[n++] = ']';
  b[n] = '\0';
  return b;
}

static void ll_print_string_data(const char* s, int len) {
  out("c\"");
  for (int i = 0; i < len; i++) {
    unsigned char c = (unsigned char)s[i];
    if (c >= 32 && c < 127 && c != '"' && c != '\\') fputc(c, ll_out);
    else out("\\%02X", c);
  }
  out("\\00\"");
}

// small integers carry their extension, like clang does (Apple arm64 needs it for C calls)
static const char* ll_ext(struct type_t* t) {
  if (t->kind != TY_INT || t->size >= 4) return "";
  return t->is_signed ? " signext" : " zeroext";
}

// parameter list for a declare: "ptr, i8 zeroext, ..."
static const char* ll_decl_params(struct func_t* f) {
  char b[2048];
  b[0] = '\0';
  for (int i = 0; i < f->nparams; i++) {
    char* piece = S("%s%s%s", i ? ", " : "", lt(f->params[i]), ll_ext(f->params[i]));
    strncat(b, piece, sizeof(b) - strlen(b) - 1);
  }
  if (f->variadic) strncat(b, f->nparams ? ", ..." : "...", sizeof(b) - strlen(b) - 1);
  return S("%s", b);
}

static const char* ll_sig(struct func_t* f) {
  char b[1024];
  b[0] = '\0';
  for (int i = 0; i < f->nparams; i++) {
    strncat(b, i ? ", " : "", sizeof(b) - strlen(b) - 1);
    strncat(b, lt(f->params[i]), sizeof(b) - strlen(b) - 1);
  }
  if (f->variadic) strncat(b, f->nparams ? ", ..." : "...", sizeof(b) - strlen(b) - 1);
  return S("%s", b);
}

static char* ll_addr(struct node_t* n);

// a call through a generated C helper: struct arguments go by address, a struct result into its hidden local
static char* ll_call_wrapped(struct node_t* n) {
  struct func_t* f = n->cfunc;
  char args[4096];
  args[0] = '\0';
  int i = 0;
  if (f->sret) snprintf(args, sizeof args, "ptr %%l%d", -n->sret_off);
  for (struct node_t* a = n->args; a != NULL; a = a->next, i++) {
    struct type_t* pt = f->params[i];
    const char* sep = (i || f->sret) ? ", " : "";
    char* piece;
    if (pt->kind == TY_STRUCT) piece = S("%sptr %s", sep, ll_addr(a));
    else piece = S("%s%s%s %s", sep, lt(pt), ll_ext(pt), ll_val(a, pt));
    strncat(args, piece, sizeof(args) - strlen(args) - 1);
  }
  if (f->sret || f->ret->kind == TY_VOID) {
    out("  call void @__nullc_w_%.*s(%s)\n", f->len, f->name, args);
    return NULL;
  }
  char* t = ll_new_tmp();
  out("  %s = call%s %s @__nullc_w_%.*s(%s)\n", t, ll_ext(f->ret), lt(f->ret), f->len, f->name, args);
  return t;
}

static char* ll_call(struct node_t* n) {
  struct func_t* f = n->cfunc;
  if (f->wrap) return ll_call_wrapped(n);
  char args[4096];
  args[0] = '\0';
  int i = 0;
  for (struct node_t* a = n->args; a != NULL; a = a->next, i++) {
    struct type_t* pt;
    if (i < f->nparams) pt = f->params[i];
    else if (a->ty->kind == TY_INT && a->ty->size < 4) pt = ty_i32;    // C promotes small ints in '...'
    else if (a->ty->kind == TY_FLOAT) pt = ty_f64;                     // and floats to double
    else pt = a->ty;
    char* piece;
    if (pt->kind == TY_STRUCT) piece = S("%sptr %s", i ? ", " : "", ll_addr(a));   // structs go by address; the callee copies
    else piece = S("%s%s%s %s", i ? ", " : "", lt(pt), ll_ext(pt), ll_val(a, pt));
    strncat(args, piece, sizeof(args) - strlen(args) - 1);
  }

  const char* callee = f->variadic ? S("%s %s (%s)", ll_ext(f->ret), lt(f->ret), ll_sig(f)) : S("%s %s", ll_ext(f->ret), lt(f->ret));
  if (f->ret->kind == TY_VOID) {
    out("  call %s @%.*s(%s)\n", callee, n->clen, n->cname, args);
    return NULL;
  }
  char* t = ll_new_tmp();
  out("  %s = call %s @%.*s(%s)\n", t, callee, n->clen, n->cname, args);
  return t;
}

// f(x) through a fn value
static char* ll_callptr(struct node_t* n) {
  struct type_t* ft = n->callee->ty->base;
  char* fp = ll_val(n->callee, n->callee->ty);
  if (n->where) {   // -debug: a null fn value stops with the line
    char* c = ll_new_tmp();
    char* bad = ll_new_label();
    char* ok = ll_new_label();
    out("  %s = icmp eq ptr %s, null\n", c, fp);
    out("  br i1 %s, label %%%s, label %%%s\n", c, bad, ok);
    ll_start_block(bad);
    char* msg = fmt_msg("%s: called a null 'fn' value", n->where);
    out("  call void @nullc.fail(ptr %s)\n  unreachable\n", ll_string(msg, (int)strlen(msg)));
    ll_start_block(ok);
  }
  char args[4096], sig[2048];
  args[0] = sig[0] = '\0';
  int i = 0;
  for (struct node_t* a = n->args; a != NULL; a = a->next, i++) {
    struct type_t* pt;
    if (i < ft->nparams) pt = ft->params[i];
    else if (a->ty->kind == TY_INT && a->ty->size < 4) pt = ty_i32;
    else if (a->ty->kind == TY_FLOAT) pt = ty_f64;
    else pt = a->ty;
    char* v = ll_val(a, pt);
    char* piece = S("%s%s%s %s", i ? ", " : "", lt(pt), ll_ext(pt), v);
    strncat(args, piece, sizeof(args) - strlen(args) - 1);
  }
  for (int k = 0; k < ft->nparams; k++) {
    char* piece = S("%s%s", k ? ", " : "", lt(ft->params[k]));
    strncat(sig, piece, sizeof(sig) - strlen(sig) - 1);
  }
  if (ft->variadic) strncat(sig, ft->nparams ? ", ..." : "...", sizeof(sig) - strlen(sig) - 1);
  if (ft->base->kind == TY_VOID) {
    out("  call void (%s) %s(%s)\n", sig, fp, args);
    return NULL;
  }
  char* t = ll_new_tmp();
  out("  %s = call%s %s (%s) %s(%s)\n", t, ll_ext(ft->base), lt(ft->base), sig, fp, args);
  return t;
}

static char* ll_logic(struct node_t* n) {
  int is_and = n->type == NODE_AND;
  char* a = ll_cond(n->left);
  char* from = ll_cur;
  char* rhs = ll_new_label();
  char* end = ll_new_label();
  if (is_and) out("  br i1 %s, label %%%s, label %%%s\n", a, rhs, end);
  else        out("  br i1 %s, label %%%s, label %%%s\n", a, end, rhs);
  ll_start_block(rhs);
  char* b = ll_cond(n->right);
  char* from2 = ll_cur;
  out("  br label %%%s\n", end);
  ll_start_block(end);
  char* t = ll_new_tmp();
  out("  %s = phi i1 [ %s, %%%s ], [ %s, %%%s ]\n", t, is_and ? "false" : "true", from, b, from2);
  return ll_bool(t);
}

static char* ll_cmp(struct node_t* n) {
  struct node_t* l = n->left;
  struct node_t* r = n->right;
  struct type_t* ot;
  if (l->ty->kind == TY_FLOAT || r->ty->kind == TY_FLOAT) {
    if (is_float_ty(l->ty) && !is_anylit(l)) ot = l->ty;
    else if (is_float_ty(r->ty) && !is_anylit(r)) ot = r->ty;
    else ot = ty_f64;
    char* fa = ll_val(l, ot);
    char* fb = ll_val(r, ot);
    const char* fp = "oeq";
    switch (n->type) {
      case NODE_EQ: fp = "oeq"; break;
      case NODE_NE: fp = "une"; break;
      case NODE_LT: fp = "olt"; break;
      case NODE_LE: fp = "ole"; break;
      case NODE_GT: fp = "ogt"; break;
      case NODE_GE: fp = "oge"; break;
      default: break;
    }
    char* fc = ll_new_tmp();
    out("  %s = fcmp %s %s %s, %s\n", fc, fp, lt(ot), fa, fb);
    return ll_bool(fc);
  }
  if (l->ty->kind == TY_PTR) ot = l->ty;
  else if (r->ty->kind == TY_PTR) ot = r->ty;
  else if (is_lit(l) && !is_lit(r)) ot = r->ty;
  else ot = l->ty;

  char* a = ll_val(l, ot);
  char* b = ll_val(r, ot);
  int sg = ot->kind == TY_INT && ot->is_signed;
  const char* pred = "eq";
  switch (n->type) {
    case NODE_EQ: pred = "eq"; break;
    case NODE_NE: pred = "ne"; break;
    case NODE_LT: pred = sg ? "slt" : "ult"; break;
    case NODE_LE: pred = sg ? "sle" : "ule"; break;
    case NODE_GT: pred = sg ? "sgt" : "ugt"; break;
    case NODE_GE: pred = sg ? "sge" : "uge"; break;
    default: break;
  }
  char* c = ll_new_tmp();
  out("  %s = icmp %s %s %s, %s\n", c, pred, lt(ot), a, b);
  return ll_bool(c);
}

static void ll_stmt(struct node_t* s);

// a ?? b : if a is null, run the fallback
static char* ll_coalesce(struct node_t* n) {
  char* v = ll_val(n->cond, n->cond->ty);
  char* c = ll_new_tmp();
  out("  %s = icmp eq ptr %s, null\n", c, v);
  char* from = ll_cur;
  char* isnull = ll_new_label();
  char* ok = ll_new_label();
  out("  br i1 %s, label %%%s, label %%%s\n", c, isnull, ok);
  ll_start_block(isnull);
  if (n->els) {
    ll_stmt(n->els);
    if (!ll_term) {   // e.g. ?? die() and die() returned
      char* msg = fmt_msg("%s: the call after '?\?' returned, but it must stop the program", n->where);
      char* m = ll_string(msg, (int)strlen(msg));
      out("  call void @nullc.fail(ptr %s)\n  unreachable\n", m);
      ll_term = 1;
    }
    ll_start_block(ok);
    return v;
  }
  char* r = ll_val(n->then, n->cond->ty);
  char* from2 = ll_cur;
  out("  br label %%%s\n", ok);
  ll_start_block(ok);
  char* t = ll_new_tmp();
  out("  %s = phi ptr [ %s, %%%s ], [ %s, %%%s ]\n", t, v, from, r, from2);
  return t;
}

// C bitfields: read the bytes that hold the bits as one integer (i8, i16, i24...), then shift and mask.
// Little-endian, like every target nullC builds for: the first field sits in the lowest bits.
static int bf_bits(struct node_t* n) { return ((n->mbit + n->mwidth + 7) / 8) * 8; }

static char* ll_bitfield_load_at(struct node_t* n, char* addr) {
  int w = bf_bits(n);
  char* raw = ll_new_tmp();
  out("  %s = load i%d, ptr %s, align 1\n", raw, w, addr);
  // move the field to the top, then shift it back down: sign-extends signed fields, zero-fills unsigned ones
  char* up = ll_new_tmp();
  out("  %s = shl i%d %s, %d\n", up, w, raw, w - n->mbit - n->mwidth);
  char* down = ll_new_tmp();
  int sgn = n->ty->is_signed && n->ty != ty_bool;
  out("  %s = %s i%d %s, %d\n", down, sgn ? "ashr" : "lshr", w, up, w - n->mwidth);
  int tb = n->ty->size * 8;
  if (n->ty == ty_bool) tb = 8;
  if (w == tb) return down;
  char* r = ll_new_tmp();
  if (w > tb) out("  %s = trunc i%d %s to i%d\n", r, w, down, tb);
  else out("  %s = %s i%d %s to i%d\n", r, sgn ? "sext" : "zext", w, down, tb);
  return r;
}

static char* ll_bitfield_load(struct node_t* n) {
  return ll_bitfield_load_at(n, ll_addr(n));
}

static void ll_bitfield_store(struct node_t* n, char* addr, char* v) {
  int w = bf_bits(n);
  int tb = n->ty == ty_bool ? 8 : n->ty->size * 8;
  char* wide = v;
  if (w != tb) {
    wide = ll_new_tmp();
    if (w > tb) out("  %s = zext i%d %s to i%d\n", wide, tb, v, w);
    else out("  %s = trunc i%d %s to i%d\n", wide, tb, v, w);
  }
  unsigned long long field = (n->mwidth >= 64 ? ~0ULL : ((1ULL << n->mwidth) - 1)) << n->mbit;
  unsigned long long all = w >= 64 ? ~0ULL : ((1ULL << w) - 1);
  char* old = ll_new_tmp();
  out("  %s = load i%d, ptr %s, align 1\n", old, w, addr);
  char* shifted = ll_new_tmp();
  out("  %s = shl i%d %s, %d\n", shifted, w, wide, n->mbit);
  char* masked = ll_new_tmp();
  out("  %s = and i%d %s, %lld\n", masked, w, shifted, (long long)(field & all));
  char* kept = ll_new_tmp();
  out("  %s = and i%d %s, %lld\n", kept, w, old, (long long)(~field & all));
  char* nv = ll_new_tmp();
  out("  %s = or i%d %s, %s\n", nv, w, kept, masked);
  out("  store i%d %s, ptr %s, align 1\n", w, nv, addr);
}

static char* ll_cached_addr;   // the target's address while ll_assign works out x op= value

static char* ll_expr(struct node_t* n) {
  switch (n->type) {
    case NODE_CACHED: {
      struct node_t* x = n->left;
      if (!ll_cached_addr) { fprintf(stderr, "nullc fatal error: compound assignment without a target\n"); exit(1); }
      if (x->type == NODE_MEMBER && x->mwidth) return ll_bitfield_load_at(x, ll_cached_addr);
      char* t = ll_new_tmp();
      if (x->type == NODE_MEMBER && x->munaligned) out("  %s = load %s, ptr %s, align 1\n", t, lt(x->ty), ll_cached_addr);
      else out("  %s = load %s, ptr %s\n", t, lt(x->ty), ll_cached_addr);
      return t;
    }

    case NODE_COALESCE:
      return ll_coalesce(n);

    case NODE_NUM:
      return ll_const(n->num_val, n->ty);

    case NODE_FNUM:
      return ll_fconst(n->fnum, n->ty);

    case NODE_STR:
      return ll_string(n->str, n->slen);

    case NODE_VAR:
    case NODE_GVAR:
    case NODE_DEREF:
    case NODE_MEMBER: {
      if (n->type == NODE_MEMBER && n->mwidth) return ll_bitfield_load(n);
      char* addr = ll_addr(n);
      char* t = ll_new_tmp();
      if (n->type == NODE_MEMBER && n->munaligned) out("  %s = load %s, ptr %s, align 1\n", t, lt(n->ty), addr);
      else out("  %s = load %s, ptr %s\n", t, lt(n->ty), addr);
      return t;
    }

    case NODE_ADDR:
      return ll_addr(n->left);

    case NODE_CAST:
      return ll_val(n->left, n->ty);

    case NODE_NEG: {
      char* v = ll_val(n->left, n->ty);
      char* t = ll_new_tmp();
      if (n->ty->kind == TY_FLOAT) out("  %s = fneg %s %s\n", t, lt(n->ty), v);
      else out("  %s = sub %s 0, %s\n", t, lt(n->ty), v);
      return t;
    }

    case NODE_BNOT: {
      char* v = ll_val(n->left, n->ty);
      char* t = ll_new_tmp();
      out("  %s = xor %s %s, -1\n", t, lt(n->ty), v);
      return t;
    }

    case NODE_NOT: {
      char* c = ll_cond(n->left);
      char* t = ll_new_tmp();
      out("  %s = xor i1 %s, true\n", t, c);
      return ll_bool(t);
    }

    case NODE_AND:
    case NODE_OR:
      return ll_logic(n);

    case NODE_EQ: case NODE_NE: case NODE_LT: case NODE_LE: case NODE_GT: case NODE_GE:
      return ll_cmp(n);

    case NODE_FUNCREF:
      return S("@%.*s", n->glen, n->gname);

    case NODE_CALLPTR:
      return ll_callptr(n);

    case NODE_CALL: {
      char* r = ll_call(n);
      if (n->cfunc->sret) {   // the struct landed in its hidden local
        char* t = ll_new_tmp();
        out("  %s = load %s, ptr %%l%d\n", t, lt(n->ty), -n->sret_off);
        return t;
      }
      return r;
    }

    default:
      break;
  }

  struct node_t* l = n->left;
  struct node_t* r = n->right;

  // pointer + index, pointer - index (the parser already multiplied the index by the element size)
  if ((n->type == NODE_ADD || n->type == NODE_SUB) && l->ty->kind == TY_PTR && r->ty->kind != TY_PTR) {
    char* base = ll_val(l, l->ty);
    char* off = ll_val(r, ty_i64);
    if (n->type == NODE_SUB) {
      char* neg = ll_new_tmp();
      out("  %s = sub i64 0, %s\n", neg, off);
      off = neg;
    }
    char* t = ll_new_tmp();
    out("  %s = getelementptr i8, ptr %s, i64 %s\n", t, base, off);
    return t;
  }

  // pointer - pointer, in bytes
  if (n->type == NODE_SUB && l->ty->kind == TY_PTR && r->ty->kind == TY_PTR) {
    char* a = ll_new_tmp();
    char* b = ll_new_tmp();
    char* d = ll_new_tmp();
    out("  %s = ptrtoint ptr %s to i64\n", a, ll_val(l, l->ty));
    out("  %s = ptrtoint ptr %s to i64\n", b, ll_val(r, r->ty));
    out("  %s = sub i64 %s, %s\n", d, a, b);
    return d;
  }

  struct type_t* ty = n->ty;
  char* a = ll_val(l, ty);
  char* b = ll_val(r, ty);
  int sg = ty->is_signed;
  const char* op;
  if (ty->kind == TY_FLOAT) {
    switch (n->type) {
      case NODE_ADD: op = "fadd"; break;
      case NODE_SUB: op = "fsub"; break;
      case NODE_MUL: op = "fmul"; break;
      case NODE_DIV: op = "fdiv"; break;
      case NODE_MOD: op = "frem"; break;
      default:
        fprintf(stderr, "nullc fatal error: bad float op %d\n", n->type);
        exit(1);
    }
    char* ft = ll_new_tmp();
    out("  %s = %s %s %s, %s\n", ft, op, lt(ty), a, b);
    return ft;
  }
  switch (n->type) {
    case NODE_ADD:  op = "add"; break;
    case NODE_SUB:  op = "sub"; break;
    case NODE_MUL:  op = "mul"; break;
    case NODE_DIV:  op = sg ? "sdiv" : "udiv"; break;
    case NODE_MOD:  op = sg ? "srem" : "urem"; break;
    case NODE_BAND: op = "and"; break;
    case NODE_BOR:  op = "or"; break;
    case NODE_BXOR: op = "xor"; break;
    case NODE_SLL:  op = "shl"; break;
    case NODE_SRA:  op = sg ? "ashr" : "lshr"; break;
    default:
      fprintf(stderr, "nullc fatal error: llvm cannot emit node %d\n", n->type);
      exit(1);
  }
  // the shift amount wraps to the type's width: x << 33 on an i32 is x << 1 (LLVM gives garbage otherwise)
  if ((n->type == NODE_SLL || n->type == NODE_SRA) && !is_lit(r)) {
    char* m = ll_new_tmp();
    out("  %s = and %s %s, %d\n", m, lt(ty), b, ty->size * 8 - 1);
    b = m;
  }

  if (n->type == NODE_DIV || n->type == NODE_MOD) {
    // x / 0 stops the program with the line, instead of giving garbage (or a crash only at -O0)
    if (!is_lit(r)) {
      char* z = ll_new_tmp();
      out("  %s = icmp eq %s %s, 0\n", z, lt(ty), b);
      char* bad = ll_new_label();
      char* ok = ll_new_label();
      out("  br i1 %s, label %%%s, label %%%s\n", z, bad, ok);
      ll_start_block(bad);
      char* msg = n->where ? fmt_msg("%s: division by zero", n->where) : fmt_msg("division by zero");
      out("  call void @nullc.fail(ptr %s)\n  unreachable\n", ll_string(msg, (int)strlen(msg)));
      ll_start_block(ok);
    }
    // MIN / -1 wraps to MIN and MIN % -1 is 0, like every other signed overflow in nullC
    if (sg && (!is_lit(r) || r->num_val == -1)) {
      char* m1 = ll_new_tmp();
      out("  %s = icmp eq %s %s, -1\n", m1, lt(ty), b);
      char* safe = ll_new_tmp();
      out("  %s = select i1 %s, %s 1, %s %s\n", safe, m1, lt(ty), lt(ty), b);
      char* q = ll_new_tmp();
      out("  %s = %s %s %s, %s\n", q, op, lt(ty), a, safe);
      char* alt = ll_new_tmp();
      if (n->type == NODE_DIV) out("  %s = sub %s 0, %s\n", alt, lt(ty), a);
      else alt = "0";
      char* res = ll_new_tmp();
      out("  %s = select i1 %s, %s %s, %s %s\n", res, m1, lt(ty), alt, lt(ty), q);
      return res;
    }
  }

  char* t = ll_new_tmp();
  out("  %s = %s %s %s, %s\n", t, op, lt(ty), a, b);
  return t;
}

static void ll_stmt(struct node_t* s);

static void ll_stmt_list(struct node_t* s) {
  for (; s != NULL; s = s->next) ll_stmt(s);
}

static void ll_print(struct node_t* e) {
  struct type_t* t = e->ty;
  if (t->kind == TY_FLOAT) {
    out("  call i32 (ptr, ...) @printf(ptr @.fmt_g, double %s)\n", ll_val(e, ty_f64));
    return;
  }
  if (t->kind == TY_PTR && t->base->kind == TY_INT && t->base->size == 1) {
    out("  call i32 (ptr, ...) @printf(ptr @.fmt_s, ptr %s)\n", ll_val(e, t));
  } else if (t->kind == TY_PTR) {
    char* w = ll_new_tmp();
    out("  %s = ptrtoint ptr %s to i64\n", w, ll_val(e, t));
    out("  call i32 (ptr, ...) @printf(ptr @.fmt_llu, i64 %s)\n", w);
  } else if (t->size == 8) {
    out("  call i32 (ptr, ...) @printf(ptr @.fmt_%s, i64 %s)\n", t->is_signed ? "lld" : "llu", ll_val(e, t));
  } else if (t->size == 4 && !t->is_signed) {
    out("  call i32 (ptr, ...) @printf(ptr @.fmt_u, i32 %s)\n", ll_val(e, t));
  } else {
    out("  call i32 (ptr, ...) @printf(ptr @.fmt_d, i32 %s)\n", ll_conv(ll_val(e, t), t, ty_i32));
  }
}

static void ll_assign(struct node_t* s) {
  struct node_t* target = s->left;
  struct type_t* t = target->ty;
  char* addr = ll_addr(target);

  if (is_aggregate(t)) {
    if (s->right == NULL) {
      out("  call void @llvm.memset.p0.i64(ptr %s, i8 0, i64 %d, i1 false)\n", addr, t->size);
    } else {
      char* src = ll_addr(s->right);
      out("  call void @llvm.memcpy.p0.p0.i64(ptr %s, ptr %s, i64 %d, i1 false)\n", addr, src, t->size);
    }
    return;
  }

  char* saved = ll_cached_addr;
  ll_cached_addr = addr;
  char* v = s->right ? ll_val(s->right, t) : ll_const(0, t);
  ll_cached_addr = saved;
  if (target->type == NODE_MEMBER && target->mwidth) { ll_bitfield_store(target, addr, v); return; }
  if (target->type == NODE_MEMBER && target->munaligned) out("  store %s %s, ptr %s, align 1\n", lt(t), v, addr);
  else out("  store %s %s, ptr %s\n", lt(t), v, addr);
}


static struct node_t* ll_defers[256];
static int ll_ndefers;
static int ll_loop_defers[256];   

static void ll_loop_push(char* brk, char* cont) {
  if (ll_nloops == 256) { fprintf(stderr, "nullc: loops nested too deep\n"); exit(1); }
  ll_break_to[ll_nloops] = brk;
  ll_continue_to[ll_nloops] = cont;
  ll_loop_defers[ll_nloops] = ll_ndefers;
  ll_nloops++;
}

static void ll_stmt(struct node_t* s);


static void ll_run_defers(int base) {
  int n = ll_ndefers;
  for (int i = n - 1; i >= base; i--) {
    ll_stmt(ll_defers[i]);
    ll_ndefers = n;   
  }
}


static void ll_scope(struct node_t* s) {
  int base = ll_ndefers;
  ll_stmt(s);
  if (!ll_term) ll_run_defers(base);
  ll_ndefers = base;
}

static void ll_stmt(struct node_t* s) {
  if (ll_term) ll_start_block(ll_new_label());

  switch (s->type) {
    case NODE_PRINT:
      ll_print(s->left);
      return;

    case NODE_ASSIGN:
      ll_assign(s);
      return;

    case NODE_CALL:
      ll_call(s);
      return;

    case NODE_CALLPTR:
      ll_callptr(s);
      return;

    case NODE_BLOCK: {
      int base = ll_ndefers;
      ll_stmt_list(s->left);
      if (!ll_term) ll_run_defers(base);
      ll_ndefers = base;
      return;
    }

    case NODE_DEFER:
      if (ll_ndefers == 256) { fprintf(stderr, "nullc: too many defers in one function\n"); exit(1); } // idk if it should be 256
      ll_defers[ll_ndefers++] = s->left;
      return;

    case NODE_IF: {
      char* c = ll_cond(s->cond);
      char* then = ll_new_label();
      char* els = ll_new_label();
      char* end = ll_new_label();
      out("  br i1 %s, label %%%s, label %%%s\n", c, then, els);
      ll_start_block(then);
      ll_scope(s->then);
      if (!ll_term) out("  br label %%%s\n", end);
      ll_start_block(els);
      if (s->els) ll_scope(s->els);
      if (!ll_term) out("  br label %%%s\n", end);
      ll_start_block(end);
      return;
    }

    case NODE_WHL: {
      char* cond = ll_new_label();
      char* body = ll_new_label();
      char* end = ll_new_label();
      out("  br label %%%s\n", cond);
      ll_start_block(cond);
      char* c = ll_cond(s->wcond);
      out("  br i1 %s, label %%%s, label %%%s\n", c, body, end);
      ll_start_block(body);
      ll_loop_push(end, cond);
      ll_scope(s->stmts);
      ll_nloops--;
      if (!ll_term) out("  br label %%%s\n", cond);
      ll_start_block(end);
      return;
    }

    case NODE_FOR: {
      if (s->finit) ll_stmt(s->finit);
      char* cond = ll_new_label();
      char* body = ll_new_label();
      char* step = ll_new_label();
      char* end = ll_new_label();
      out("  br label %%%s\n", cond);
      ll_start_block(cond);
      if (s->fcond) {
        char* c = ll_cond(s->fcond);
        out("  br i1 %s, label %%%s, label %%%s\n", c, body, end);
      } else {
        out("  br label %%%s\n", body);
      }
      ll_start_block(body);
      ll_loop_push(end, step);
      ll_scope(s->fbody);
      ll_nloops--;
      if (!ll_term) out("  br label %%%s\n", step);
      ll_start_block(step);
      if (s->fstep) ll_stmt(s->fstep);
      if (!ll_term) out("  br label %%%s\n", cond);
      ll_start_block(end);
      return;
    }

    case NODE_BREAK:
      ll_run_defers(ll_loop_defers[ll_nloops - 1]);
      out("  br label %%%s\n", ll_break_to[ll_nloops - 1]);
      ll_term = 1;
      return;

    case NODE_CONTINUE:
      ll_run_defers(ll_loop_defers[ll_nloops - 1]);
      out("  br label %%%s\n", ll_continue_to[ll_nloops - 1]);
      ll_term = 1;
      return;

    case NODE_RET: {
      if (!s->left) {
        ll_run_defers(0);
        out("  ret void\n");
      } else {
        char* v = ll_val(s->left, ll_ret);   // the value first, then the defers (return p->x; with defer free(p);)
        ll_run_defers(0);
        out("  ret %s %s\n", lt(ll_ret), v);
      }
      ll_term = 1;
      return;
    }

    default:
      fprintf(stderr, "nullc fatal error: llvm cannot emit statement %d\n", s->type);
      exit(1);
  }
}

static void ll_func(struct node_t* f) {
  ll_ret = f->fret;
  ll_tmp = 0;
  ll_nloops = 0;
  ll_ndefers = 0;

  char params[1024];
  params[0] = '\0';
  for (int i = 0; i < f->nparam; i++) {
    struct type_t* t = f->lvars[i].ty;
    char* piece;
    if (t->kind == TY_STRUCT) piece = S("%sptr %%a%d", i ? ", " : "", i);   
    else piece = S("%s%s%s %%a%d", i ? ", " : "", lt(t), ll_ext(t), i);
    strncat(params, piece, sizeof(params) - strlen(params) - 1);
  }

  // null_pointer_is_valid: without it LLVM treats a null dereference as impossible and deletes or
  // rewrites the code (garbage reads, lost writes, skipped calls) instead of letting it crash
  out("define%s %s @%.*s(%s) null_pointer_is_valid {\n", ll_ext(ll_ret), lt(ll_ret), f->flen, f->fname, params);
  ll_cur = "entry";
  ll_term = 0;
  out("entry:\n");

  for (int i = 0; i < f->nlocal; i++) {
    struct type_t* t = f->lvars[i].ty;
    out("  %%l%d = alloca %s, align %d\n", -f->lvars[i].offset, lt(t), t->align);
  }
  for (int i = 0; i < f->nparam; i++) {
    struct type_t* t = f->lvars[i].ty;
    if (t->kind == TY_STRUCT)   
      out("  call void @llvm.memcpy.p0.p0.i64(ptr %%l%d, ptr %%a%d, i64 %d, i1 false)\n", -f->lvars[i].offset, i, t->size);
    else
      out("  store %s %%a%d, ptr %%l%d\n", lt(t), i, -f->lvars[i].offset);
  }

  ll_stmt(f->funblock);

  if (!ll_term) {
    if (ll_ret->kind == TY_VOID) out("  ret void\n");
    else out("  ret %s %s\n", lt(ll_ret), ll_const(0, ll_ret));
  }
  out("}\n\n");
}

static void ll_program(struct parser_t* p, struct node_t* tree) {
  ll_p = p;
  out("; nullC llvm\n\n");

  for (int i = 0; i < p->nglobals; i++) {
    struct var_t* g = &p->globals[i];
    if (g->is_extern) {
      // two names can point at one C variable; declare each symbol once
      const char* sym = g->sym ? g->sym : g->name;
      int seen = 0;
      for (int j = 0; j < i; j++) {
        struct var_t* h = &p->globals[j];
        if (h->is_extern && strcmp(h->sym ? h->sym : h->name, sym) == 0) seen = 1;
      }
      if (!seen) out("@%s = external global %s\n", sym, lt(g->ty));
    } else if (g->ainit) {
      int k = 0;
      char* init = ll_const_array(g->ty, g->ainit, &k);
      out("@%.*s = global %s %s, align %d\n", g->len, g->name, ll_array_type(g->ty), init, g->ty->align);
    } else if (is_aggregate(g->ty)) {
      out("@%.*s = global %s zeroinitializer, align %d\n", g->len, g->name, lt(g->ty), g->ty->align);
    } else if (g->ty->kind == TY_FLOAT) {
      out("@%.*s = global %s %s\n", g->len, g->name, lt(g->ty), ll_fconst(g->finit, g->ty));
    } else if (g->init_str) {
      out("@%.*s = global ptr %s\n", g->len, g->name, ll_string(g->init_str, g->init_strlen));
    } else if (g->init_fn) {
      out("@%.*s = global ptr @%s\n", g->len, g->name, g->init_fn);
    } else {
      out("@%.*s = global %s %s\n", g->len, g->name, lt(g->ty), ll_const(g->init, g->ty));
    }
  }

  out("@.fmt_d = private unnamed_addr constant [4 x i8] c\"%%d\\0A\\00\"\n");
  out("@.fmt_u = private unnamed_addr constant [4 x i8] c\"%%u\\0A\\00\"\n");
  out("@.fmt_lld = private unnamed_addr constant [6 x i8] c\"%%lld\\0A\\00\"\n");
  out("@.fmt_llu = private unnamed_addr constant [6 x i8] c\"%%llu\\0A\\00\"\n");
  out("@.fmt_g = private unnamed_addr constant [4 x i8] c\"%%g\\0A\\00\"\n");
  out("@.fmt_s = private unnamed_addr constant [4 x i8] c\"%%s\\0A\\00\"\n");
  out("declare void @llvm.memset.p0.i64(ptr, i8, i64, i1)\n");
  out("declare void @llvm.memcpy.p0.p0.i64(ptr, ptr, i64, i1)\n");

  int have_printf = 0;
  for (int i = 0; i < p->nfuncs; i++) {
    struct func_t* f = &p->funcs[i];
    if (name_eq(f->name, f->len, "printf", 6)) have_printf = 1;
    int is_printf = name_eq(f->name, f->len, "printf", 6);
    if (f->wrap) {
      if (!f->used) continue;
      char b[2048];
      int n = snprintf(b, sizeof b, "%s", f->sret ? "ptr" : "");
      for (int k = 0; k < f->nparams && n < (int)sizeof b; k++) {
        struct type_t* pt = f->params[k];
        n += snprintf(b + n, sizeof b - n, "%s%s%s", (k || f->sret) ? ", " : "", pt->kind == TY_STRUCT ? "ptr" : lt(pt), pt->kind == TY_STRUCT ? "" : ll_ext(pt));
      }
      if (f->sret) out("declare void @__nullc_w_%.*s(%s)\n", f->len, f->name, b);
      else out("declare%s %s @__nullc_w_%.*s(%s)\n", ll_ext(f->ret), lt(f->ret), f->len, f->name, b);
      continue;
    }
    if (!f->defined && (f->used || is_printf)) out("declare%s %s @%.*s(%s)\n", ll_ext(f->ret), lt(f->ret), f->len, f->name, ll_decl_params(f));
  }
  if (!have_printf) out("declare i32 @printf(ptr, ...)\n");

  // nullc.fail(msg): print a runtime error and stop
  int have_fflush = 0, have_abort = 0;
  for (int i = 0; i < p->nfuncs; i++) {
    struct func_t* f = &p->funcs[i];
    if (!f->defined && !f->used) continue;
    if (name_eq(f->name, f->len, "fflush", 6)) have_fflush = 1;
    if (name_eq(f->name, f->len, "abort", 5)) have_abort = 1;
  }
  if (!have_fflush) out("declare i32 @fflush(ptr)\n");
  if (!have_abort) out("declare void @abort()\n");
  out("define private void @nullc.fail(ptr %%m) cold noreturn {\n");
  out("  call i32 (ptr, ...) @printf(ptr @.fmt_s, ptr %%m)\n");
  out("  call i32 @fflush(ptr null)\n");
  out("  call void @abort()\n");
  out("  unreachable\n}\n");
  out("\n");

  for (struct node_t* f = tree; f != NULL; f = f->next) ll_func(f);

  for (int i = 0; i < ll_nstrs; i++) {
    out("@.str.%d = private unnamed_addr constant [%d x i8] ", i, ll_strlens[i] + 1);
    ll_print_string_data(ll_strs[i], ll_strlens[i]);
    out("\n");
  }
}

// main driver

char* read_file(const char* path) {
  FILE* f = fopen(path,"rb");
  if (!f) return NULL;

  fseek(f,0,SEEK_END);
  long size = ftell(f);
  rewind(f);
  if (size < 0) { fclose(f); return NULL; }

  char* buf = malloc((size_t)size + 1);
  if (!buf) { fclose(f); return NULL; }
  size_t n = fread(buf,1,(size_t)size,f);
  buf[n] = '\0';
  fclose(f);

  return buf;
}


static void usage(void) {
  fprintf(stderr,
    "usage:\n"
    "  nullc file.nc -o prog      compile to a program\n"
    "  nullc file.nc              compile to a program named after the file\n"
    "  nullc run file.nc [args]   compile and run it right away\n"
    "  nullc -emit-llvm file.nc   prints the LLVM IR instead\n"
    "  nullc -check file.nc       only check for errors\n"
    "  nullc -logo                prints the nullC logo\n"
    "options:\n"
    "  -O0 -O1 -O2 -O3            optimization level (default -O2)\n"
    "  -lNAME -LDIR               link a C library, e.g. -lm or -lSDL2\n"
    "  -framework NAME -FDIR      macOS: link a framework, e.g. -framework ApplicationServices\n"
    "  -IDIR -DNAME[=VALUE]       for imported C headers: where to look, and #defines\n"
    "  -keep-ll                   keep the generated .ll file next to the program\n"
    "  -debug                     stop with the file and line when a null pointer is used\n");
}

// the folder nullc itself lives in, so it can find lib/std.nc after being installed
static const char* find_exe_dir(const char* argv0) {
  static char buf[4096];
  buf[0] = '\0';
#if defined(_WIN32)
  GetModuleFileNameA(NULL, buf, sizeof buf);
#elif defined(__APPLE__)
  extern int _NSGetExecutablePath(char* buf, unsigned int* size);
  unsigned int size = sizeof buf;
  if (_NSGetExecutablePath(buf, &size) != 0) buf[0] = '\0';
#elif defined(__linux__)
  long n = readlink("/proc/self/exe", buf, sizeof buf - 1);
  buf[n > 0 ? n : 0] = '\0';
#endif
  if (!buf[0]) snprintf(buf, sizeof buf, "%s", argv0);
  int slash = last_slash(buf);
  if (slash < 0) return ".";
  buf[slash] = '\0';
  return buf;
}

// run a command line; Windows' cmd.exe needs the whole line wrapped in one more pair of quotes :)
static int run_command(const char* cmd) {
#ifdef _WIN32
  char* w = malloc(strlen(cmd) + 3);
  sprintf(w, "\"%s\"", cmd);
  int rc = system(w);
  free(w);
  return rc;
#else
  return system(cmd);
#endif
}

// wrap an argument in quotes for the shell
static void append_arg(char* cmd, size_t cap, const char* arg) {
  size_t n = strlen(cmd);
#ifdef _WIN32
  snprintf(cmd + n, cap - n, " \"%s\"", arg);
#else
  if (n + 4 >= cap) return;
  cmd[n++] = ' ';
  cmd[n++] = '\'';
  for (const char* c = arg; *c && n + 5 < cap; c++) {
    if (*c == '\'') { memcpy(cmd + n, "'\\''", 4); n += 4; }
    else cmd[n++] = *c;
  }
  cmd[n++] = '\'';
  cmd[n] = '\0';
#endif
}

// the C helpers for the C functions this program calls but nullC can't call directly; NULL if none
static char* write_wrappers(struct parser_t* p, const char* base) {
  int any = 0;
  for (int i = 0; i < p->nfuncs; i++) if (p->funcs[i].wrap && p->funcs[i].used) any = 1;
  if (!any) return NULL;
  char* path = malloc(strlen(base) + 16);
  sprintf(path, "%s.wrap.c", base);
  FILE* f = fopen(path, "wb");
  if (!f) { fprintf(stderr, "nullc: cannot write '%s'\n", path); exit(1); }
  fprintf(f, "// generated by nullc: C helpers for C functions nullC can't call directly\n");
  for (int i = 0; i < nwrap_headers; i++) fprintf(f, "#include \"%s\"\n", wrap_headers[i]);
  for (int i = 0; i < p->nfuncs; i++) if (p->funcs[i].wrap && p->funcs[i].used) fputs(p->funcs[i].wrap_def, f);
  fclose(f);
  return path;
}

void print_logo() {
  for (size_t i = 0; i < (sizeof(LOGO) / sizeof(LOGO[0])); i++) {
    puts(LOGO[i]);
  }
}

int main(int argc, char** argv) {
  const char* input = NULL;
  const char* output = NULL;
  const char* opt = "-O2";
  const char* libs[64];
  int nlibs = 0;
  int emit_llvm = 0, run = 0, keep_ll = 0, check = 0;
  int run_argc = 0;
  char** run_argv = NULL;

  for (int i = 1; i < argc; i++) {
    const char* a = argv[i];
    if (strcmp(a, "-logo") == 0) {print_logo(); return 0;} // i know its useless but kinda cool
    if (i == 1 && strcmp(a, "run") == 0) { run = 1; continue; }
    if (run && input) { run_argc = argc - i; run_argv = argv + i; break; }
    if (strcmp(a, "-o") == 0 && i + 1 < argc) { output = argv[++i]; continue; }
    if (strcmp(a, "-emit-llvm") == 0) { emit_llvm = 1; continue; }
    if (strcmp(a, "-check") == 0) { check = 1; continue; }
    if (strcmp(a, "-debug") == 0) { opt_debug = 1; continue; }
    if (strcmp(a, "-keep-ll") == 0) { keep_ll = 1; continue; }
    if (a[0] == '-' && a[1] == 'O' && a[2] && !a[3]) { opt = a; continue; }
    if ((a[0] == '-' && (a[1] == 'l' || a[1] == 'L')) && nlibs < 64) { libs[nlibs++] = a; continue; }
    if (strcmp(a, "-framework") == 0) {   // macOS: -framework Cocoa
      if (i + 1 >= argc) { fprintf(stderr, "nullc: -framework needs a name, e.g. -framework ApplicationServices\n"); return 1; }
      if (nlibs < 63) { libs[nlibs++] = a; libs[nlibs++] = argv[++i]; }
      continue;
    }
    if (a[0] == '-' && a[1] == 'F' && a[2]) {   // macOS: -F/path/to/Frameworks
      if (nlibs < 64) libs[nlibs++] = a;
      if (nfw_dirs < 16) fw_dirs[nfw_dirs++] = a;
      continue;
    }
    if (a[0] == '-' && (a[1] == 'I' || a[1] == 'D')) {   // -I/path, -DNAME=1: for the C headers you import
      char both[4096];
      if (!a[2]) {
        if (i + 1 >= argc) { fprintf(stderr, "nullc: %s needs a value\n", a); return 1; }
        snprintf(both, sizeof both, "%s%s", a, argv[++i]);
      } else snprintf(both, sizeof both, "%s", a);
      append_arg(cli_cflags, sizeof cli_cflags, both);
      continue;
    }
    if (strcmp(a, "-h") == 0 || strcmp(a, "--help") == 0) { usage(); return 0; }
    if (a[0] == '-') { fprintf(stderr, "nullc: unknown option '%s'\n", a); usage(); return 1; }
    if (input) { fprintf(stderr, "nullc: only one input file (use import for more)\n"); return 1; }
    input = a;
  }

  if (!input) { usage(); return 1; }

  exe_dir = find_exe_dir(argv[0]);

  static struct parser_t p;
  p.cur_ret = ty_int;
  p.import_keys[p.nimports] = canon_path(input);   // so importing the main file from itself is a no-op
  p.imports[p.nimports++] = input;
  char* src = read_file(input);
  if (!src) {
    fprintf(stderr, "nullc: cannot open '%s'\n", input);
    return 1;
  }
  parse_file(&p, input, src);
  check_undefined(&p);
  if (check) return 0;
  if (!emit_llvm) {
    struct func_t* m = find_func(&p, "main", 4);
    if (!m || !m->defined) {
      fprintf(stderr, "%s: error: no 'main' function\n  help: every program starts at: int main() { ... }\n", input);
      return 1;
    }
  }

  // -emit-llvm: just the IR, to stdout or to -o
  if (emit_llvm) {
    ll_out = output ? fopen(output, "wb") : stdout;
    if (!ll_out) { fprintf(stderr, "nullc: cannot write '%s'\n", output); return 1; }
    ll_program(&p, p.prog_head);
    if (output) fclose(ll_out);
    char* wpath = write_wrappers(&p, output ? output : "nullc_out");
    if (wpath) fprintf(stderr, "nullc: note: this program calls C functions through helpers in '%s'; compile that file with it\n", wpath);
    return 0;
  }

  // the program's name: -o, or the input without ".nc"
  char exe[4096];
  if (run) {
#ifdef _WIN32
    snprintf(exe, sizeof exe, "nullc_run_tmp.exe");
#else
    snprintf(exe, sizeof exe, "/tmp/nullc_run_%d", (int)getpid());
#endif
  } else if (output) {
    snprintf(exe, sizeof exe, "%s", output);
  } else {
    snprintf(exe, sizeof exe, "%s", input);
    size_t n = strlen(exe);
    if (n > 3 && strcmp(exe + n - 3, ".nc") == 0) exe[n - 3] = '\0';
    else snprintf(exe, sizeof exe, "a.out");
#ifdef _WIN32
    strncat(exe, ".exe", sizeof exe - strlen(exe) - 1);
#endif
  }

  char llpath[4200];
  snprintf(llpath, sizeof llpath, "%s.ll", exe);
  ll_out = fopen(llpath, "wb");
  if (!ll_out) { fprintf(stderr, "nullc: cannot write '%s'\n", llpath); return 1; }
  ll_program(&p, p.prog_head);
  fclose(ll_out);

  // clang turns the IR into a program and links the C library
  const char* cc = getenv("NULLC_CC");
  char cmd[16384];
  snprintf(cmd, sizeof cmd, "%s", cc ? cc : "clang");
  append_arg(cmd, sizeof cmd, opt);
  append_arg(cmd, sizeof cmd, "-Wno-override-module");
  append_arg(cmd, sizeof cmd, llpath);
  char* wpath = write_wrappers(&p, exe);   // C helpers for struct-by-value / static inline C functions
  char wobj[4300] = "";
  if (wpath) snprintf(wobj, sizeof wobj, "%s.o", wpath);
  append_arg(cmd, sizeof cmd, "-o");
  append_arg(cmd, sizeof cmd, exe);
  for (int i = 0; i < nlibs; i++) append_arg(cmd, sizeof cmd, libs[i]);
#ifdef __linux__
  append_arg(cmd, sizeof cmd, "-lm");
#endif
#if defined(_WIN32) && !defined(__MINGW32__)
  append_arg(cmd, sizeof cmd, "-llegacy_stdio_definitions");   // printf & co. live here with Microsoft's C library
#endif

  int rc;
  if (wpath) {

    rc = 1;
    for (int lto = 1; lto >= 0 && rc != 0; lto--) {
      char wc[16700];
      snprintf(wc, sizeof wc, "%s", cc ? cc : "clang");
      append_arg(wc, sizeof wc, "-c");
      append_arg(wc, sizeof wc, "-O2");
      if (lto) append_arg(wc, sizeof wc, "-flto");
      for (int i = 0; i < nwrap_headers; i++) append_arg(wc, sizeof wc, wrap_dirs[i]);
      for (int i = 0; i < nfw_dirs; i++) append_arg(wc, sizeof wc, fw_dirs[i]);
      const char* cflags = c_flags();
      if (cflags) { size_t n = strlen(wc); snprintf(wc + n, sizeof wc - n, " %s", cflags); }
      append_arg(wc, sizeof wc, "-x");
      append_arg(wc, sizeof wc, "c");
      append_arg(wc, sizeof wc, wpath);
      append_arg(wc, sizeof wc, "-o");
      append_arg(wc, sizeof wc, wobj);
      char lc[16700];
      snprintf(lc, sizeof lc, "%s", cmd);
      append_arg(lc, sizeof lc, wobj);
      if (lto) append_arg(lc, sizeof lc, "-flto");
      if (lto) {   // quiet: a failure here just means "try without LTO"
#ifdef _WIN32
        { size_t n = strlen(wc); snprintf(wc + n, sizeof wc - n, " 2> NUL"); }
        { size_t n = strlen(lc); snprintf(lc + n, sizeof lc - n, " 2> NUL"); }
#else
        { size_t n = strlen(wc); snprintf(wc + n, sizeof wc - n, " 2> /dev/null"); }
        { size_t n = strlen(lc); snprintf(lc + n, sizeof lc - n, " 2> /dev/null"); }
#endif
      }
      rc = run_command(wc);
      if (rc == 0) rc = run_command(lc);
    }
    remove(wobj);
  } else {
    rc = run_command(cmd);
  }
  if (!keep_ll) remove(llpath);
  if (wpath && !keep_ll) remove(wpath);
  if (rc != 0) {
    fprintf(stderr, "nullc: clang failed (is clang installed? set NULLC_CC to use another one)\n");
    return 1;
  }

  if (!run) return 0;

  char rcmd[16384];
  snprintf(rcmd, sizeof rcmd, "%s", "");
  append_arg(rcmd, sizeof rcmd, exe);
  for (int i = 0; i < run_argc; i++) append_arg(rcmd, sizeof rcmd, run_argv[i]);
  int status = run_command(rcmd + 1);
  remove(exe);
#ifdef _WIN32
  return status;
#else
  return WIFEXITED(status) ? WEXITSTATUS(status) : 1;
#endif
}
