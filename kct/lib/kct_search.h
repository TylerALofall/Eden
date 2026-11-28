/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | kct_search.h: answers #include for search.h (14). 7-bit ASCII, A-21 subset, zero heap, zero float, deterministic. */

#define KCT_HDR_KCT_SEARCH_H 1
/* POSIX search.h action and visit constants */
#define FIND 0
#define ENTER 1
#define preorder 0
#define postorder 1
#define endorder 2
#define leaf 3
struct kct_entry {
    char *key;
    void *data;
};
