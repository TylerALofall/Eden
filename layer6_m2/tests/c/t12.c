/* NOTE 101 - THE TUNNEL MAP v1.2 | LAYER 6 STEP 6.1b | C0 test t12: short-circuit does not evaluate the right side */
long main() {
    long z;
    long r;
    long s;
    z = 0;
    s = 0;
    r = (z && (s = 9)) + (1 || (s = 9));
    return r * 10 + s;
}
