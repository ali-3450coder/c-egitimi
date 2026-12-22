/* test_jobs.c — is tablosu icin birim testleri (ctest.h). Tablo mantigi saftir
 * (surec yok); bu yuzden durum gecisleri note_* primitifleriyle surulur - ham
 * waitpid durum degerlerini sentezlemeye gerek yok. M19.3b Bolum 6. */
#include "jobs.h"
#include "ctest.h"
#include <string.h>

static int streq(const char *a, const char *b) { return strcmp(a, b) == 0; }

static void test_add_find_count(void)
{
    jobs_init();
    pid_t pids[2] = { 1000, 1001 };
    struct job *j = job_add(1000, pids, 2, "sleep 5 | cat", 1);
    ASSERT_TRUE(j != NULL);
    ASSERT_EQ_INT(j->id, 1);
    ASSERT_EQ_INT(jobs_count(), 1);
    ASSERT_TRUE(job_find_by_id(1) == j);
    ASSERT_TRUE(job_find_by_pgid(1000) == j);
    ASSERT_TRUE(streq(j->cmd, "sleep 5 | cat"));
    ASSERT_EQ_INT(j->state, JOB_RUNNING);
}

static void test_stop_and_continue(void)
{
    jobs_init();
    pid_t pids[1] = { 2000 };
    job_add(2000, pids, 1, "sleep 5", 1);
    job_note_stop(2000);
    ASSERT_EQ_INT(job_find_by_pgid(2000)->state, JOB_STOPPED);
    job_note_cont(2000);
    ASSERT_EQ_INT(job_find_by_pgid(2000)->state, JOB_RUNNING);
}

static void test_multi_pid_done(void)
{
    jobs_init();
    pid_t pids[2] = { 3000, 3001 };
    struct job *j = job_add(3000, pids, 2, "a | b", 1);
    job_note_exit(3000);
    ASSERT_EQ_INT(j->state, JOB_RUNNING);   /* biri hala canli */
    job_note_exit(3001);
    ASSERT_EQ_INT(j->state, JOB_DONE);      /* ikisi de gitti -> DONE */
}

static void test_current_and_reap(void)
{
    jobs_init();
    pid_t p1[1] = { 4000 };
    pid_t p2[1] = { 5000 };
    job_add(4000, p1, 1, "first", 1);
    struct job *second = job_add(5000, p2, 1, "second", 1);
    ASSERT_TRUE(job_current() == second);   /* en yuksek done-olmayan id */

    job_note_exit(5000);                    /* second DONE oldu */
    jobs_reap_report();                     /* biten isleri yazdirir + kaldirir */
    ASSERT_EQ_INT(jobs_count(), 1);         /* yalnizca 'first' kalir */
    ASSERT_TRUE(job_find_by_pgid(4000) != NULL);
}

int main(void)
{
    RUN_TEST(test_add_find_count);
    RUN_TEST(test_stop_and_continue);
    RUN_TEST(test_multi_pid_done);
    RUN_TEST(test_current_and_reap);
    return CTEST_REPORT();
}
