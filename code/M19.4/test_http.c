/* test_http.c — artimli HTTP parser + yanit insaci icin birim testleri.
 * Parser saf oldugundan, her vaka (kismi, tam, keep-alive, bozuk, govde) bir
 * soket olmadan birim-testlenebilir. Ucdan-uca davranis, gercek curl ile
 * test_server.sh tarafindan kapsanir. M19.4 Bolum 6. */
#include "http.h"
#include "ctest.h"
#include <string.h>

static int streq(const char *a, const char *b) { return strcmp(a, b) == 0; }

static void test_complete_get(void)
{
    const char *r = "GET /hello HTTP/1.1\r\nHost: x\r\n\r\n";
    struct http_request req;
    ASSERT_EQ_INT(http_parse(r, strlen(r), &req), 1);
    ASSERT_TRUE(streq(req.method, "GET"));
    ASSERT_TRUE(streq(req.path, "/hello"));
    ASSERT_TRUE(streq(req.version, "HTTP/1.1"));
    ASSERT_EQ_INT(req.keepalive, 1);            /* HTTP/1.1 varsayilan kalici */
    ASSERT_EQ_INT(req.content_length, -1);
}

static void test_partial_needs_more(void)
{
    const char *r = "GET / HTTP/1.1\r\nHost:";   /* henuz \r\n\r\n yok */
    struct http_request req;
    ASSERT_EQ_INT(http_parse(r, strlen(r), &req), 0);
}

static void test_http10_default_close(void)
{
    const char *r = "GET / HTTP/1.0\r\n\r\n";
    struct http_request req;
    ASSERT_EQ_INT(http_parse(r, strlen(r), &req), 1);
    ASSERT_EQ_INT(req.keepalive, 0);            /* HTTP/1.0 varsayilan close */
}

static void test_connection_close_overrides(void)
{
    const char *r = "GET / HTTP/1.1\r\nConnection: close\r\n\r\n";
    struct http_request req;
    ASSERT_EQ_INT(http_parse(r, strlen(r), &req), 1);
    ASSERT_EQ_INT(req.keepalive, 0);
}

static void test_body_incomplete_then_complete(void)
{
    struct http_request req;
    const char *partial = "POST / HTTP/1.1\r\nContent-Length: 5\r\n\r\nab";
    ASSERT_EQ_INT(http_parse(partial, strlen(partial), &req), 0);   /* 3 bayt daha lazim */
    const char *full = "POST / HTTP/1.1\r\nContent-Length: 5\r\n\r\nabcde";
    ASSERT_EQ_INT(http_parse(full, strlen(full), &req), 1);
    ASSERT_EQ_INT(req.content_length, 5);
}

static void test_malformed_request_line(void)
{
    const char *r = "garbage\r\n\r\n";            /* yalnizca bir token */
    struct http_request req;
    ASSERT_EQ_INT(http_parse(r, strlen(r), &req), -1);
}

static void test_build_response(void)
{
    char out[512];
    const char *body = "hi\n";
    int n = http_build_response(out, sizeof out, 200, "OK", "text/plain",
                                body, strlen(body), 1, 0);
    ASSERT_TRUE(n > 0);
    ASSERT_TRUE(strstr(out, "HTTP/1.1 200 OK\r\n") == out);
    ASSERT_TRUE(strstr(out, "Content-Length: 3\r\n") != NULL);
    ASSERT_TRUE(strstr(out, "Connection: keep-alive\r\n") != NULL);
    ASSERT_TRUE(strstr(out, "\r\n\r\nhi\n") != NULL);
}

static void test_build_head_omits_body(void)
{
    char out[512];
    const char *body = "hello";
    int n = http_build_response(out, sizeof out, 200, "OK", "text/plain",
                                body, strlen(body), 0, 1);   /* head_only */
    ASSERT_TRUE(n > 0);
    ASSERT_TRUE(strstr(out, "Content-Length: 5\r\n") != NULL);  /* baslik korundu */
    ASSERT_TRUE(strstr(out, "hello") == NULL);                  /* govde atlandi */
}

int main(void)
{
    RUN_TEST(test_complete_get);
    RUN_TEST(test_partial_needs_more);
    RUN_TEST(test_http10_default_close);
    RUN_TEST(test_connection_close_overrides);
    RUN_TEST(test_body_incomplete_then_complete);
    RUN_TEST(test_malformed_request_line);
    RUN_TEST(test_build_response);
    RUN_TEST(test_build_head_omits_body);
    return CTEST_REPORT();
}
