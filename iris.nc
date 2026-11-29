int fib(int x) {
    if (x < 2) return 1;
    return fib(x - 2) + fib(x - 1);
}

int main() {
    int counter = 0;

    while (counter != 10) {
        print(fib(counter));
        counter := counter + 1;
    }

}