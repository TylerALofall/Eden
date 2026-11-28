/* NOTE 101 - THE TUNNEL MAP v1.2 | LAYER 6 STEP 6.1c | C0 test t14: if/else chains and nesting = 23 */
long main() {
    long a;
    long r;
    a = 5;
    r = 0;
    if (a > 3) { r = r + 1; } else { r = r + 100; }
    if (a < 3) { r = r + 10; } else { if (a == 5) { r = r + 20; } else { r = r + 40; } }
    if (a) r = r + 2;
    return r;
}
