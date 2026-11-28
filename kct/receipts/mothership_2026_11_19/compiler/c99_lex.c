#include "c99_lex.h"

static int is_space(char c)
{
    return (c == ' ' || c == '\t' || c == '\r' || c == '\n') ? 1 : 0;
}

static int is_alpha(char c)
{
    return ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_') ? 1 : 0;
}

static int is_digit(char c)
{
    return (c >= '0' && c <= '9') ? 1 : 0;
}

static int hex_val(char c)
{
    if (c >= '0' && c <= '9') { return (int)(c - '0'); }
    if (c >= 'a' && c <= 'f') { return 10 + (int)(c - 'a'); }
    if (c >= 'A' && c <= 'F') { return 10 + (int)(c - 'A'); }
    return -1;
}

static int str_eq(const char *a, const char *b)
{
    size_t i = 0U;
    while (i < SHAKTI_LEX_TEXT_CAP) {
        if (a[i] != b[i]) { return 0; }
        if (a[i] == '\0') { return 1; }
        i++;
    }
    return 0;
}

static void set_err(
    struct shakti_c99_lex_result *res,
    int code,
    uint32_t line,
    uint32_t col,
    const char *msg
)
{
    size_t i;
    res->status = code;
    res->err_line = line;
    res->err_col = col;
    for (i = 0U; i < sizeof(res->err_msg) - 1U && msg[i] != '\0'; i++) {
        res->err_msg[i] = msg[i];
    }
    res->err_msg[i] = '\0';
}

static int push_token(
    struct shakti_c99_lex_result *res,
    enum shakti_c99_tok_kind kind,
    uint32_t line,
    uint32_t col,
    uint64_t int_val,
    const char *text,
    size_t text_len
)
{
    struct shakti_c99_token *tok;
    size_t i;

    if (res->count >= SHAKTI_LEX_MAX_TOKENS) {
        set_err(res, SHAKTI_LEX_ERR_CAPACITY, line, col, "token stream capacity exhausted");
        return 0;
    }
    if (text_len >= SHAKTI_LEX_TEXT_CAP) {
        set_err(res, SHAKTI_LEX_ERR_TOK_LEN, line, col, "token exceeds 63 chars");
        return 0;
    }

    tok = &res->tokens[res->count];
    tok->kind = kind;
    tok->line = line;
    tok->col = col;
    tok->int_val = int_val;
    for (i = 0U; i < text_len; i++) {
        tok->text[i] = text[i];
    }
    tok->text[text_len] = '\0';
    res->count++;
    return 1;
}

static enum shakti_c99_tok_kind classify_ident(const char *s, int *out_unsupported)
{
    *out_unsupported = 0;
    if (str_eq(s, "void"))     { return TOK_KW_VOID; }
    if (str_eq(s, "char"))     { return TOK_KW_CHAR; }
    if (str_eq(s, "int"))      { return TOK_KW_INT; }
    if (str_eq(s, "uint32_t")) { return TOK_KW_UINT32; }
    if (str_eq(s, "uint64_t")) { return TOK_KW_UINT64; }
    if (str_eq(s, "const"))    { return TOK_KW_CONST; }
    if (str_eq(s, "if"))       { return TOK_KW_IF; }
    if (str_eq(s, "else"))     { return TOK_KW_ELSE; }
    if (str_eq(s, "while"))    { return TOK_KW_WHILE; }
    if (str_eq(s, "for"))      { return TOK_KW_FOR; }
    if (str_eq(s, "return"))   { return TOK_KW_RETURN; }
    if (str_eq(s, "sizeof"))   { return TOK_KW_SIZEOF; }

    /* Explicitly reject unsupported C99 keywords rather than treating as identifiers */
    if (str_eq(s, "float") || str_eq(s, "double") || str_eq(s, "_Complex") ||
        str_eq(s, "goto") || str_eq(s, "switch") || str_eq(s, "union")) {
        *out_unsupported = 1;
    }
    return TOK_IDENT;
}

int shakti_c99_lex(
    const char *src,
    size_t src_len,
    struct shakti_c99_lex_result *res
)
{
    size_t i = 0U;
    uint32_t line = 1U;
    uint32_t col = 1U;

    if (res == NULL) {
        return SHAKTI_LEX_ERR_NULL;
    }
    res->count = 0U;
    res->status = SHAKTI_LEX_OK;
    res->err_line = 0U;
    res->err_col = 0U;
    res->err_msg[0] = '\0';

    if (src == NULL) {
        set_err(res, SHAKTI_LEX_ERR_NULL, 1U, 1U, "null source pointer");
        return SHAKTI_LEX_ERR_NULL;
    }
    if (src_len > SHAKTI_LEX_MAX_SRC) {
        set_err(res, SHAKTI_LEX_ERR_SRC_BOUND, 1U, 1U, "source exceeds 4096 byte limit");
        return SHAKTI_LEX_ERR_SRC_BOUND;
    }

    while (i < src_len && src[i] != '\0') {
        char c = src[i];

        /* Whitespace */
        if (is_space(c)) {
            if (c == '\n') {
                line++;
                col = 1U;
            } else {
                col++;
            }
            i++;
            continue;
        }

        /* Line comment // ... */
        if (c == '/' && (i + 1U) < src_len && src[i + 1U] == '/') {
            i += 2U;
            col += 2U;
            while (i < src_len && src[i] != '\0' && src[i] != '\n') {
                i++;
                col++;
            }
            continue;
        }

        /* Block comment */
        if (c == '/' && (i + 1U) < src_len && src[i + 1U] == '*') {
            uint32_t c_line = line;
            uint32_t c_col = col;
            int closed = 0;
            i += 2U;
            col += 2U;
            while ((i + 1U) < src_len && src[i] != '\0') {
                if (src[i] == '*' && src[i + 1U] == '/') {
                    i += 2U;
                    col += 2U;
                    closed = 1;
                    break;
                }
                if (src[i] == '\n') {
                    line++;
                    col = 1U;
                } else {
                    col++;
                }
                i++;
            }
            if (!closed) {
                set_err(res, SHAKTI_LEX_ERR_UNTERM_CMT, c_line, c_col, "unterminated block comment");
                return SHAKTI_LEX_ERR_UNTERM_CMT;
            }
            continue;
        }

        /* Preprocessor directives explicitly rejected */
        if (c == '#') {
            set_err(res, SHAKTI_LEX_ERR_PREPROC, line, col, "preprocessor directives unsupported in subset");
            return SHAKTI_LEX_ERR_PREPROC;
        }

        /* Identifiers and keywords */
        if (is_alpha(c)) {
            char buf[SHAKTI_LEX_TEXT_CAP];
            size_t len = 0U;
            uint32_t tok_col = col;
            int unsup = 0;
            enum shakti_c99_tok_kind kind;

            while (i < src_len && (is_alpha(src[i]) || is_digit(src[i]))) {
                if (len >= SHAKTI_LEX_TEXT_CAP - 1U) {
                    set_err(res, SHAKTI_LEX_ERR_TOK_LEN, line, tok_col, "identifier exceeds 63 chars");
                    return SHAKTI_LEX_ERR_TOK_LEN;
                }
                buf[len++] = src[i++];
                col++;
            }
            buf[len] = '\0';
            kind = classify_ident(buf, &unsup);
            if (unsup) {
                set_err(res, SHAKTI_LEX_ERR_UNSUPPORTED, line, tok_col, "unsupported C99 keyword");
                return SHAKTI_LEX_ERR_UNSUPPORTED;
            }
            if (!push_token(res, kind, line, tok_col, 0ULL, buf, len)) {
                return res->status;
            }
            continue;
        }

        /* Integer literals (decimal and 0x hex); reject floats and malformed suffixes */
        if (is_digit(c)) {
            char buf[SHAKTI_LEX_TEXT_CAP];
            size_t len = 0U;
            uint32_t tok_col = col;
            uint64_t val = 0ULL;

            if (c == '0' && (i + 1U) < src_len && (src[i + 1U] == 'x' || src[i + 1U] == 'X')) {
                buf[len++] = src[i++];
                buf[len++] = src[i++];
                col += 2U;
                if (i >= src_len || hex_val(src[i]) < 0) {
                    set_err(res, SHAKTI_LEX_ERR_BAD_NUMBER, line, tok_col, "malformed hex literal");
                    return SHAKTI_LEX_ERR_BAD_NUMBER;
                }
                while (i < src_len && hex_val(src[i]) >= 0) {
                    uint64_t d = (uint64_t)hex_val(src[i]);
                    if (val > (UINT64_MAX >> 4U)) {
                        set_err(res, SHAKTI_LEX_ERR_INT_OVF, line, tok_col, "hex literal overflows uint64");
                        return SHAKTI_LEX_ERR_INT_OVF;
                    }
                    val = (val << 4U) | d;
                    if (len < SHAKTI_LEX_TEXT_CAP - 1U) {
                        buf[len++] = src[i];
                    }
                    i++;
                    col++;
                }
            } else {
                while (i < src_len && is_digit(src[i])) {
                    uint64_t d = (uint64_t)(src[i] - '0');
                    if (val > (UINT64_MAX - d) / 10ULL) {
                        set_err(res, SHAKTI_LEX_ERR_INT_OVF, line, tok_col, "decimal literal overflows uint64");
                        return SHAKTI_LEX_ERR_INT_OVF;
                    }
                    val = val * 10ULL + d;
                    if (len < SHAKTI_LEX_TEXT_CAP - 1U) {
                        buf[len++] = src[i];
                    }
                    i++;
                    col++;
                }
            }

            if (i < src_len && (src[i] == '.' || is_alpha(src[i]))) {
                set_err(res, SHAKTI_LEX_ERR_UNSUPPORTED, line, tok_col, "float or suffix literal unsupported");
                return SHAKTI_LEX_ERR_UNSUPPORTED;
            }
            buf[len] = '\0';
            if (!push_token(res, TOK_INT_LIT, line, tok_col, val, buf, len)) {
                return res->status;
            }
            continue;
        }

        /* String literals */
        if (c == '"') {
            char buf[SHAKTI_LEX_TEXT_CAP];
            size_t len = 0U;
            uint32_t tok_col = col;
            int closed = 0;

            i++;
            col++;
            while (i < src_len && src[i] != '\0' && src[i] != '\n') {
                if (src[i] == '"') {
                    i++;
                    col++;
                    closed = 1;
                    break;
                }
                if (src[i] == '\\' && (i + 1U) < src_len) {
                    if (len + 2U >= SHAKTI_LEX_TEXT_CAP) {
                        set_err(res, SHAKTI_LEX_ERR_TOK_LEN, line, tok_col, "string exceeds 63 chars");
                        return SHAKTI_LEX_ERR_TOK_LEN;
                    }
                    buf[len++] = src[i++];
                    buf[len++] = src[i++];
                    col += 2U;
                    continue;
                }
                if (len >= SHAKTI_LEX_TEXT_CAP - 1U) {
                    set_err(res, SHAKTI_LEX_ERR_TOK_LEN, line, tok_col, "string exceeds 63 chars");
                    return SHAKTI_LEX_ERR_TOK_LEN;
                }
                buf[len++] = src[i++];
                col++;
            }
            if (!closed) {
                set_err(res, SHAKTI_LEX_ERR_UNTERM_STR, line, tok_col, "unterminated string literal");
                return SHAKTI_LEX_ERR_UNTERM_STR;
            }
            buf[len] = '\0';
            if (!push_token(res, TOK_STR_LIT, line, tok_col, 0ULL, buf, len)) {
                return res->status;
            }
            continue;
        }

        /* Two-character operators */
        if ((i + 1U) < src_len) {
            char n = src[i + 1U];
            if (c == '=' && n == '=') {
                if (!push_token(res, TOK_EQ, line, col, 0ULL, "==", 2U)) { return res->status; }
                i += 2U; col += 2U; continue;
            }
            if (c == '!' && n == '=') {
                if (!push_token(res, TOK_NEQ, line, col, 0ULL, "!=", 2U)) { return res->status; }
                i += 2U; col += 2U; continue;
            }
            if (c == '<' && n == '=') {
                if (!push_token(res, TOK_LE, line, col, 0ULL, "<=", 2U)) { return res->status; }
                i += 2U; col += 2U; continue;
            }
            if (c == '>' && n == '=') {
                if (!push_token(res, TOK_GE, line, col, 0ULL, ">=", 2U)) { return res->status; }
                i += 2U; col += 2U; continue;
            }
            if (c == '&' && n == '&') {
                if (!push_token(res, TOK_AND_AND, line, col, 0ULL, "&&", 2U)) { return res->status; }
                i += 2U; col += 2U; continue;
            }
            if (c == '|' && n == '|') {
                if (!push_token(res, TOK_OR_OR, line, col, 0ULL, "||", 2U)) { return res->status; }
                i += 2U; col += 2U; continue;
            }
        }

        /* Single-character punctuation & operators */
        {
            enum shakti_c99_tok_kind sk = TOK_EOF;
            char sbuf[2];
            sbuf[0] = c;
            sbuf[1] = '\0';
            switch (c) {
                case '(': sk = TOK_LPAREN; break;
                case ')': sk = TOK_RPAREN; break;
                case '{': sk = TOK_LBRACE; break;
                case '}': sk = TOK_RBRACE; break;
                case '[': sk = TOK_LBRACKET; break;
                case ']': sk = TOK_RBRACKET; break;
                case ';': sk = TOK_SEMI; break;
                case ',': sk = TOK_COMMA; break;
                case '=': sk = TOK_ASSIGN; break;
                case '<': sk = TOK_LT; break;
                case '>': sk = TOK_GT; break;
                case '+': sk = TOK_PLUS; break;
                case '-': sk = TOK_MINUS; break;
                case '*': sk = TOK_STAR; break;
                case '/': sk = TOK_SLASH; break;
                case '%': sk = TOK_PERCENT; break;
                case '&': sk = TOK_AMP; break;
                case '|': sk = TOK_PIPE; break;
                case '!': sk = TOK_BANG; break;
                default:
                    set_err(res, SHAKTI_LEX_ERR_BAD_CHAR, line, col, "unexpected character");
                    return SHAKTI_LEX_ERR_BAD_CHAR;
            }
            if (!push_token(res, sk, line, col, 0ULL, sbuf, 1U)) {
                return res->status;
            }
            i++;
            col++;
        }
    }

    if (!push_token(res, TOK_EOF, line, col, 0ULL, "", 0U)) {
        return res->status;
    }
    return SHAKTI_LEX_OK;
}

int shakti_c99_lex_format_diag(
    const struct shakti_c99_lex_result *res,
    struct shakti_diag_buf *out
)
{
    int ok = 1;
    if (res == NULL || out == NULL) {
        return 0;
    }
    if (res->status == SHAKTI_LEX_OK) {
        if (!shakti_diag_puts_bounded(out, "C99_LEX: status=OK tokens=", 26U)) { ok = 0; }
        if (!shakti_diag_put_u64(out, (uint64_t)res->count)) { ok = 0; }
        if (!shakti_diag_puts_bounded(out, "/", 1U)) { ok = 0; }
        if (!shakti_diag_put_u64(out, (uint64_t)SHAKTI_LEX_MAX_TOKENS)) { ok = 0; }
        if (!shakti_diag_puts_bounded(out, "\r\n", 2U)) { ok = 0; }
    } else {
        if (!shakti_diag_puts_bounded(out, "C99_LEX: status=ERR code=", 25U)) { ok = 0; }
        if (!shakti_diag_put_u64(out, (uint64_t)res->status)) { ok = 0; }
        if (!shakti_diag_puts_bounded(out, " line=", 6U)) { ok = 0; }
        if (!shakti_diag_put_u64(out, (uint64_t)res->err_line)) { ok = 0; }
        if (!shakti_diag_puts_bounded(out, " col=", 5U)) { ok = 0; }
        if (!shakti_diag_put_u64(out, (uint64_t)res->err_col)) { ok = 0; }
        if (!shakti_diag_puts_bounded(out, " msg=", 5U)) { ok = 0; }
        if (!shakti_diag_puts_bounded(out, res->err_msg, sizeof(res->err_msg))) { ok = 0; }
        if (!shakti_diag_puts_bounded(out, "\r\n", 2U)) { ok = 0; }
    }
    return (ok && !out->truncated) ? 1 : 0;
}
