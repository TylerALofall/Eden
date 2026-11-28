struct kct_obj { char *base; unsigned long cap; };
struct kct_obj { char *base; unsigned long cap; };
long main() {
    struct kct_obj h;
    h.cap = 5;
    return h.cap;
}
