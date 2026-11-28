/* a comment with # and #define inside */
#define V /* inside */ 7 // after
#if V == 7 /* multi
line comment */
long f() { return V; }
#endif/*x*/
// #define V 9
long main() { return f(); }
