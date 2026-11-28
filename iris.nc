int swap(int* a , int* b) {
    *a := *a ^ *b;
    *b := *b ^ *a;
    *a := *a ^ *b;

    return 0;
}

int main() {
    int x := 10;
    int y := 20;
    print (x);
    print (y);
    int z := swap(&x,&y);
    print (x);
    print (y);
}