#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include "c99_lex.h"

static int g_tests_run = 0;
static int g_tests_failed = 0;

#define CHECK(cond, msg) do { \
    g_tests_run++; \
    if (!(cond)) { \
        g_tests_failed++; \
        fprintf(stderr, "FAIL [%s:%d]: %s\n", __FILE__, __LINE__, (msg)); \
    } \
} while (0)

static void test_valid_c99_subset_program(void)
{
    static const char prog[] =
        "/* boot helper */\n"
        "uint64_t add_hex(uint64_t a) {\n"
        "    if (a >= 0x10 && a != 0) {\n"
        "        return a + 42;\n"
        "    }\n"
        "    return 0;\n"
        "}\n";
    struct shakti_c99_lex_result res;
    struct shakti_diag_buf buf;
    char sbuf[128];

    CHECK(shakti_c99_lex(prog, sizeof(prog) - 1U, &res) == SHAKTI_LEX_OK, "valid C99 subset lexes OK");
    CHECK(res.count == 29U, "exact 28 tokens + TOK_EOF = 29");
    CHECK(res.tokens[0].kind == TOK_KW_UINT64 && res.tokens[0].line == 2U && res.tokens[0].col == 1U,
          "uint64_t at line 2 col 1");
    CHECK(res.tokens[1].kind == TOK_IDENT && strcmp(res.tokens[1].text, "add_hex") == 0, "ident add_hex");
    CHECK(res.tokens[11].kind == TOK_INT_LIT && res.tokens[11].int_val == 16ULL, "0x10 == 16");
    CHECK(res.tokens[21].kind == TOK_INT_LIT && res.tokens[21].int_val == 42ULL, "42 == 42");
    CHECK(res.tokens[res.count - 1U].kind == TOK_EOF, "last token is TOK_EOF");

    shakti_diag_init(&buf, sbuf, sizeof(sbuf));
    CHECK(shakti_c99_lex_format_diag(&res, &buf) == 1, "format OK diag");
    CHECK(strcmp(buf.data, "C99_LEX: status=OK tokens=29/256\r\n") == 0, "exact OK diag line");
}

static void test_adversarial_rejections_and_limits(void)
{
    struct shakti_c99_lex_result res;
    struct shakti_diag_buf buf;
    char sbuf[160];
    char many_semi[300];
    char long_ident[80];

    /* 1. NULL & oversized source */
    CHECK(shakti_c99_lex(NULL, 10U, &res) == SHAKTI_LEX_ERR_NULL, "NULL src rejected");
    CHECK(shakti_c99_lex("int x;", SHAKTI_LEX_MAX_SRC + 1U, &res) == SHAKTI_LEX_ERR_SRC_BOUND,
          "oversized src_len rejected");

    /* 2. Preprocessor directive explicitly rejected */
    CHECK(shakti_c99_lex("int x;\n#include <stdio.h>\n", 26U, &res) == SHAKTI_LEX_ERR_PREPROC,
          "preprocessor directive rejected");
    CHECK(res.err_line == 2U && res.err_col == 1U, "exact error line 2 col 1");

    /* 3. Unsupported float keyword and float literal */
    CHECK(shakti_c99_lex("float x;", 8U, &res) == SHAKTI_LEX_ERR_UNSUPPORTED,
          "float keyword rejected");
    CHECK(shakti_c99_lex("int x = 1.5;", 12U, &res) == SHAKTI_LEX_ERR_UNSUPPORTED,
          "float literal 1.5 rejected");

    /* 4. Unterminated comment and unterminated string */
    CHECK(shakti_c99_lex("/* unclosed", 11U, &res) == SHAKTI_LEX_ERR_UNTERM_CMT,
          "unterminated block comment rejected");
    CHECK(shakti_c99_lex("char *s = \"abc\n", 15U, &res) == SHAKTI_LEX_ERR_UNTERM_STR,
          "unterminated string rejected");

    /* 5. Integer overflow and malformed hex */
    CHECK(shakti_c99_lex("99999999999999999999;", 21U, &res) == SHAKTI_LEX_ERR_INT_OVF,
          "decimal uint64 overflow rejected");
    CHECK(shakti_c99_lex("0x10000000000000000;", 20U, &res) == SHAKTI_LEX_ERR_INT_OVF,
          "hex uint64 overflow rejected");
    CHECK(shakti_c99_lex("0x;", 3U, &res) == SHAKTI_LEX_ERR_BAD_NUMBER,
          "malformed hex 0x rejected");

    /* 6. Identifier > 63 chars */
    memset(long_ident, 'a', sizeof(long_ident));
    long_ident[79] = '\0';
    CHECK(shakti_c99_lex(long_ident, 79U, &res) == SHAKTI_LEX_ERR_TOK_LEN,
          "oversized identifier rejected");

    /* 7. Token stream capacity exhaustion (>256 tokens) */
    memset(many_semi, ';', sizeof(many_semi));
    CHECK(shakti_c99_lex(many_semi, sizeof(many_semi), &res) == SHAKTI_LEX_ERR_CAPACITY,
          ">256 tokens rejected with ERR_CAPACITY");

    /* 8. Diagnostic formatting on error */
    shakti_c99_lex("int @;", 6U, &res);
    CHECK(res.status == SHAKTI_LEX_ERR_BAD_CHAR && res.err_col == 5U, "bad char '@' at col 5");
    shakti_diag_init(&buf, sbuf, sizeof(sbuf));
    CHECK(shakti_c99_lex_format_diag(&res, &buf) == 1, "format ERR diag");
    CHECK(strcmp(buf.data, "C99_LEX: status=ERR code=11 line=1 col=5 msg=unexpected character\r\n") == 0,
          "exact ERR diag line");
}

int main(void)
{
    test_valid_c99_subset_program();
    test_adversarial_rejections_and_limits();

    printf("TEST_C99_LEX: run=%d failed=%d status=%s\n",
           g_tests_run, g_tests_failed, (g_tests_failed == 0) ? "PASS" : "FAIL");
    return (g_tests_failed == 0) ? 0 : 1;
}
