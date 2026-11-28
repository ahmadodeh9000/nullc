int main() {
    int x := 10;
    int*p := &x;

    x := 20;
    print(*p);
}