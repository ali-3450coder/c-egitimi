/* test_parser.c — parse_line icin birim testleri (ctest.h sozlesmesi). Parser
 * saftir (surec yok); bu yuzden tamamen birim-testlenebilir; ucdan-uca calistirma
 * test_shell.sh ile kapsanir. M19.3a Bolum 6. */
#include "parser.h"
#include "ctest.h"
#include <string.h>

static int streq(const char *a, const char *b) { return strcmp(a, b) == 0; }

/* Her ayristirma icin taze arena; boylece token'lar testler arasi aliaslamaz. */
static struct arena mk_arena(unsigned char *buf, size_t n)
{
    struct arena a;
    arena_init(&a, buf, n);
    return a;
}

static void test_simple_command(void)
{
    unsigned char buf[1024];
    struct arena a = mk_arena(buf, sizeof buf);
    struct pipeline pl;
    ASSERT_EQ_INT(parse_line("echo hello world", &pl, &a), 0);
    ASSERT_EQ_INT(pl.ncmds, 1);
    ASSERT_EQ_INT(pl.cmds[0].argc, 3);
    ASSERT_TRUE(streq(pl.cmds[0].argv[0], "echo"));
    ASSERT_TRUE(streq(pl.cmds[0].argv[2], "world"));
    ASSERT_TRUE(pl.cmds[0].argv[3] == NULL);
}

static void test_pipeline(void)
{
    unsigned char buf[1024];
    struct arena a = mk_arena(buf, sizeof buf);
    struct pipeline pl;
    ASSERT_EQ_INT(parse_line("ls -l | grep c | wc -l", &pl, &a), 0);
    ASSERT_EQ_INT(pl.ncmds, 3);
    ASSERT_TRUE(streq(pl.cmds[0].argv[0], "ls"));
    ASSERT_TRUE(streq(pl.cmds[2].argv[0], "wc"));
}

static void test_redirection(void)
{
    unsigned char buf[1024];
    struct arena a = mk_arena(buf, sizeof buf);
    struct pipeline pl;
    ASSERT_EQ_INT(parse_line("cat < in.txt > out.txt", &pl, &a), 0);
    ASSERT_TRUE(streq(pl.cmds[0].infile, "in.txt"));
    ASSERT_TRUE(streq(pl.cmds[0].outfile, "out.txt"));
    ASSERT_EQ_INT(pl.cmds[0].append, 0);
}

static void test_append_and_glued_operator(void)
{
    unsigned char buf[1024];
    struct arena a = mk_arena(buf, sizeof buf);
    struct pipeline pl;
    /* '>>' ve bir bir sozcuge (log) bosluksuz bitisik bir operator. */
    ASSERT_EQ_INT(parse_line("echo hi>>log", &pl, &a), 0);
    ASSERT_EQ_INT(pl.cmds[0].argc, 2);
    ASSERT_TRUE(streq(pl.cmds[0].outfile, "log"));
    ASSERT_EQ_INT(pl.cmds[0].append, 1);
}

static void test_background(void)
{
    unsigned char buf[1024];
    struct arena a = mk_arena(buf, sizeof buf);
    struct pipeline pl;
    ASSERT_EQ_INT(parse_line("sleep 1 &", &pl, &a), 0);
    ASSERT_EQ_INT(pl.background, 1);
    ASSERT_EQ_INT(pl.cmds[0].argc, 2);
}

static void test_blank_line(void)
{
    unsigned char buf[256];
    struct arena a = mk_arena(buf, sizeof buf);
    struct pipeline pl;
    ASSERT_EQ_INT(parse_line("   ", &pl, &a), 0);
    ASSERT_EQ_INT(pl.ncmds, 0);            /* calistiracak sey yok */
}

static void test_syntax_errors(void)
{
    unsigned char buf[256];
    struct arena a = mk_arena(buf, sizeof buf);
    struct pipeline pl;
    ASSERT_EQ_INT(parse_line("| ls", &pl, &a), -1);          /* basta pipe */
    a = mk_arena(buf, sizeof buf);
    ASSERT_EQ_INT(parse_line("ls |", &pl, &a), -1);          /* sonda pipe */
    a = mk_arena(buf, sizeof buf);
    ASSERT_EQ_INT(parse_line("cat >", &pl, &a), -1);         /* eksik dosya adi */
    a = mk_arena(buf, sizeof buf);
    ASSERT_EQ_INT(parse_line("echo hi & extra", &pl, &a), -1); /* '&' son degil */
}

int main(void)
{
    RUN_TEST(test_simple_command);
    RUN_TEST(test_pipeline);
    RUN_TEST(test_redirection);
    RUN_TEST(test_append_and_glued_operator);
    RUN_TEST(test_background);
    RUN_TEST(test_blank_line);
    RUN_TEST(test_syntax_errors);
    return CTEST_REPORT();
}
