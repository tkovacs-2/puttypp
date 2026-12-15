#include "testassert.h"
#include <stdio.h>
#include <stdlib.h>

void testsuite_sftpbe();
void testsuite_sftpbe_failures();
void testsuite_sftpbe_unicode();
void testsuite_linenoise();
void free_reverse_mappings();

DEFINE_ASSERT_FAIL_COUNTER;

void console_print_error_msg(const char *prefix, const char *msg)
{
    fputs(prefix, stderr);
    fputs(": ", stderr);
    fputs(msg, stderr);
    fputc('\n', stderr);
    fflush(stderr);
}

void cleanup_exit(int code)
{
    exit(code);
}

int main()
{
    testsuite_sftpbe();
    testsuite_sftpbe_failures();
    testsuite_sftpbe_unicode();
    testsuite_linenoise();

    free_reverse_mappings();
    ASSERT_CHECK_FAIL_COUNT();
    return 0;
}
