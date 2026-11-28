/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | kct_unwind.h: answers #include for unwind.h (24). 7-bit ASCII, A-21 subset, zero heap, zero float, deterministic. */

#define KCT_HDR_KCT_UNWIND_H 1
/* Itanium/x86-64 unwind.h reason codes */
#define _URC_NO_REASON 0
#define _URC_FOREIGN_EXCEPTION_CAUGHT 1
#define _URC_FATAL_PHASE2_ERROR 2
#define _URC_FATAL_PHASE1_ERROR 3
#define _URC_NORMAL_STOP 4
#define _URC_END_OF_STACK 5
#define _URC_HANDLER_FOUND 6
#define _URC_INSTALL_CONTEXT 7
#define _URC_CONTINUE_UNWIND 8
