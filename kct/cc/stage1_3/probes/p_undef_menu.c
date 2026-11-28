#undef EINVAL
#define EINVAL 99
long main() {
    return EINVAL;
}
