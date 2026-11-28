/* NOTE 101 | KCT STAGE 2A refusal r75b | GNU's comma-eating ', ## __VA_ARGS__', not C99: 75 */
#define E(a, ...) a , ## __VA_ARGS__
#if E(1, 2)
long main() { return 1; }
#endif
