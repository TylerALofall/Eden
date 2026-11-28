#ifndef SHAKTI_C99_LEX_H
#define SHAKTI_C99_LEX_H

#include <stddef.h>
#include <stdint.h>
#include "diag_fmt.h"

/*
 * Milestone 4 Task 1 (M4-T1):
 * Freestanding C99 subset lexer with fixed-capacity token stream,
 * line/column diagnostics, and explicit rejection of unsupported features.
 */

#define SHAKTI_LEX_MAX_TOKENS 256U
#define SHAKTI_LEX_TEXT_CAP   64U
#define SHAKTI_LEX_MAX_SRC    4096U

enum shakti_c99_tok_kind {
    TOK_EOF = 0,
    TOK_IDENT,
    TOK_INT_LIT,
    TOK_STR_LIT,

    /* Supported C99 subset keywords */
    TOK_KW_VOID,
    TOK_KW_CHAR,
    TOK_KW_INT,
    TOK_KW_UINT32,
    TOK_KW_UINT64,
    TOK_KW_CONST,
    TOK_KW_IF,
    TOK_KW_ELSE,
    TOK_KW_WHILE,
    TOK_KW_FOR,
    TOK_KW_RETURN,
    TOK_KW_SIZEOF,

    /* Punctuation & operators */
    TOK_LPAREN,
    TOK_RPAREN,
    TOK_LBRACE,
    TOK_RBRACE,
    TOK_LBRACKET,
    TOK_RBRACKET,
    TOK_SEMI,
    TOK_COMMA,
    TOK_ASSIGN,
    TOK_EQ,
    TOK_NEQ,
    TOK_LT,
    TOK_LE,
    TOK_GT,
    TOK_GE,
    TOK_PLUS,
    TOK_MINUS,
    TOK_STAR,
    TOK_SLASH,
    TOK_PERCENT,
    TOK_AMP,
    TOK_AND_AND,
    TOK_PIPE,
    TOK_OR_OR,
    TOK_BANG
};

/* Explicit lexer status codes */
#define SHAKTI_LEX_OK             0
#define SHAKTI_LEX_ERR_NULL       1
#define SHAKTI_LEX_ERR_SRC_BOUND  2
#define SHAKTI_LEX_ERR_PREPROC    3
#define SHAKTI_LEX_ERR_UNSUPPORTED 4
#define SHAKTI_LEX_ERR_UNTERM_CMT 5
#define SHAKTI_LEX_ERR_UNTERM_STR 6
#define SHAKTI_LEX_ERR_BAD_NUMBER 7
#define SHAKTI_LEX_ERR_INT_OVF    8
#define SHAKTI_LEX_ERR_TOK_LEN    9
#define SHAKTI_LEX_ERR_CAPACITY   10
#define SHAKTI_LEX_ERR_BAD_CHAR   11

struct shakti_c99_token {
    enum shakti_c99_tok_kind kind;
    uint32_t line;
    uint32_t col;
    uint64_t int_val;
    char     text[SHAKTI_LEX_TEXT_CAP];
};

struct shakti_c99_lex_result {
    struct shakti_c99_token tokens[SHAKTI_LEX_MAX_TOKENS];
    size_t   count;
    int      status;
    uint32_t err_line;
    uint32_t err_col;
    char     err_msg[64];
};

/*
 * Tokenizes `src` up to `src_len` bytes (bounded by SHAKTI_LEX_MAX_SRC).
 * Returns SHAKTI_LEX_OK (0) on success, or SHAKTI_LEX_ERR_* on error
 * (and populates res->status, err_line, err_col, err_msg).
 */
int shakti_c99_lex(
    const char *src,
    size_t src_len,
    struct shakti_c99_lex_result *res
);

/* Formats a plain-text, screen-reader-friendly diagnostic line into `out`. */
int shakti_c99_lex_format_diag(
    const struct shakti_c99_lex_result *res,
    struct shakti_diag_buf *out
);

#endif /* SHAKTI_C99_LEX_H */
