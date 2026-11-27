int fib(int n) {
    if (n == 1 || n == 0) {
        return 1;
    }

    return fib (n - 1) + fib(n - 2); 
}

int main() {
    int i = 0;
    while (i < 5) {
        print(fib(i));
        i = i + 1;
    }

    return 0;
}