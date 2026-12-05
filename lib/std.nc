// @author: Ahmad Odeh
// @about : nullC standard library


// calling c functions (kinda cheating lol)

# output functions
extern i32 printf(u8* fmt, ...);
extern i32 puts(u8* s);
extern i32 putchar(i32 c);

# basic memory
extern void* malloc(u64 n);
extern void* calloc(u64 count, u64 size);
extern void* realloc(void* p, u64 n);
extern void free(void* p);
extern void* memset(void* p, i32 c, u64 n);
extern void* memcpy(void* dst, void* src, u64 n);

# basic strings
extern u64 strlen(u8* s);
extern i32 strcmp(u8* a, u8* b);
extern i32 strncmp(u8* a, u8* b, u64 n);

# basic file 
extern void* fopen(u8* path, u8* mode);
extern i32 fclose(void* f);
extern u64 fread(void* buf, u64 size, u64 count, void* f);
extern u64 fwrite(void* buf, u64 size, u64 count, void* f);

extern void exit(i32 code);




# helpers 

bool str_eq(u8* a, u8* b) {
  return strcmp(a, b) == 0;
}

void print_str(u8* s) {
  printf("%s", s);
}

void println(u8* s) {
    printf("%s\n",s);
}

void newline() {
  putchar(10);
}


