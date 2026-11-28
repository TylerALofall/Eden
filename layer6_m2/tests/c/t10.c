/* NOTE 101 - THE TUNNEL MAP v1.2 | LAYER 6 STEP 6.1b | C0 test t10: negative division truncates toward zero */
long main() {
    long a;
    a = -7;
    return (a / 2 + 10) * 10 + (a % 2 + 5);
}
