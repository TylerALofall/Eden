/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | kct_zlib.h: answers #include for zlib.h (23). 7-bit ASCII, A-21 subset, zero heap, zero float, deterministic. */

#define KCT_HDR_KCT_ZLIB_H 1
/* zlib.h deterministic status, flush, and compression-level constants */
#define Z_NO_FLUSH 0
#define Z_PARTIAL_FLUSH 1
#define Z_SYNC_FLUSH 2
#define Z_FULL_FLUSH 3
#define Z_FINISH 4
#define Z_BLOCK 5
#define Z_OK 0
#define Z_STREAM_END 1
#define Z_NEED_DICT 2
#define Z_ERRNO -1
#define Z_STREAM_ERROR -2
#define Z_DATA_ERROR -3
#define Z_MEM_ERROR -4
#define Z_BUF_ERROR -5
#define Z_VERSION_ERROR -6
#define Z_NO_COMPRESSION 0
#define Z_BEST_SPEED 1
#define Z_BEST_COMPRESSION 9
#define Z_DEFAULT_COMPRESSION -1
#define Z_DEFLATED 8
