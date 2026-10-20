/* ft_printf adversarial review harness (Linux / GNU ld).
 * Build: cc -Wall -Wextra -Werror -g -I. ft_printf_stress_main.c \
 *           ./libftprintf.a -Wl,--wrap=write -o printf_stress
 * Run:   ./printf_stress
 *        valgrind --leak-check=full --show-leak-kinds=all ./printf_stress
 *
 * All calls use valid formats and correctly typed arguments. NULL %s and
 * NULL %p are deliberately isolated as glibc-specific expectations.
 * This test is NOT part of the 42 submission; keep outside submitted sources.
 */
#define _POSIX_C_SOURCE 200809L
#include "ft_printf.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <limits.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define GREEN "\033[32m"
#define RED "\033[31m"
#define YELLOW "\033[33m"
#define CYAN "\033[36m"
#define RESET "\033[0m"

typedef struct s_capture {
    FILE *file;
    int retval;
    long bytes;
} t_capture;

static int g_total = 0;
static int g_failed = 0;
static int g_skipped = 0;

/* GNU ld --wrap lets us simulate short writes and failures in ft_printf.
 * It only interposes references linked through the wrap mechanism; it does
 * not replace glibc's internal calls. Default mode forwards to the real write.
 */
enum e_fault { F_NONE, F_SHORT, F_FAIL, F_ZERO };
static enum e_fault g_fault = F_NONE;
static size_t g_short_limit = 3;
static int g_success_before_fail = 0;
static int g_calls = 0;
static int g_last_calls = 0;

ssize_t __real_write(int fd, const void *buf, size_t count);
ssize_t __wrap_write(int fd, const void *buf, size_t count)
{
    if (fd == STDOUT_FILENO && g_fault != F_NONE) {
        g_calls++;
        if (g_fault == F_FAIL && g_calls > g_success_before_fail) {
            errno = EIO;
            return -1;
        }
        if (g_fault == F_ZERO)
            return 0;
        if (g_fault == F_SHORT && count > g_short_limit)
            count = g_short_limit;
        if (g_fault == F_FAIL && count > g_short_limit)
            count = g_short_limit;
    }
    return __real_write(fd, buf, count);
}

static void reset_fault(void)
{
    g_fault = F_NONE;
    g_calls = 0;
    g_success_before_fail = 0;
}

static void result(const char *label, int ok, const char *detail)
{
    g_total++;
    if (!ok)
        g_failed++;
    fprintf(stderr, "%s[%s]%s %-47s %s\n", ok ? GREEN : RED,
        ok ? "OK" : "KO", RESET, label, detail ? detail : "");
}

static int redirect_begin(FILE **file, int *saved)
{
    fflush(stdout);
    *saved = dup(STDOUT_FILENO);
    if (*saved < 0)
        return -1;
    *file = tmpfile();
    if (*file == NULL) {
        close(*saved);
        return -1;
    }
    if (dup2(fileno(*file), STDOUT_FILENO) < 0) {
        fclose(*file);
        close(*saved);
        return -1;
    }
    clearerr(stdout);
    return 0;
}

static int redirect_end(FILE *file, int saved, t_capture *cap)
{
    int ok;

    ok = (fflush(stdout) == 0);
    if (dup2(saved, STDOUT_FILENO) < 0)
        ok = 0;
    close(saved);
    clearerr(stdout);
    if (fseek(file, 0L, SEEK_END) != 0)
        ok = 0;
    cap->bytes = ftell(file);
    if (cap->bytes < 0 || fseek(file, 0L, SEEK_SET) != 0)
        ok = 0;
    cap->file = file;
    return ok ? 0 : -1;
}

static int compare_streams(FILE *a, FILE *b, long *first_diff)
{
    unsigned char aa[4096];
    unsigned char bb[4096];
    size_t na, nb, i;
    long offset;

    offset = 0;
    for (;;) {
        na = fread(aa, 1, sizeof(aa), a);
        nb = fread(bb, 1, sizeof(bb), b);
        for (i = 0; i < na && i < nb; i++) {
            if (aa[i] != bb[i]) {
                *first_diff = offset + (long)i;
                return 0;
            }
        }
        if (na != nb) {
            *first_diff = offset + (long)i;
            return 0;
        }
        if (na == 0)
            return !ferror(a) && !ferror(b);
        offset += (long)na;
    }
}

static void compare_capture(const char *name, t_capture a, t_capture b, int valid)
{
    long mismatch;
    int same;
    char detail[192];

    mismatch = -1;
    same = valid && a.retval == b.retval && a.bytes == b.bytes;
    if (valid && !compare_streams(a.file, b.file, &mismatch))
        same = 0;
    if (same)
        snprintf(detail, sizeof(detail), "ret=%d bytes=%ld", b.retval, b.bytes);
    else
        snprintf(detail, sizeof(detail), "expected ret=%d/bytes=%ld, got ret=%d/bytes=%ld, first differing byte=%ld",
            a.retval, a.bytes, b.retval, b.bytes, mismatch);
    result(name, same, detail);
    if (a.file)
        fclose(a.file);
    if (b.file)
        fclose(b.file);
}

/* IMPORTANT: arguments must not have side effects. Evaluated once by each printf. */
#define TEST(name, ...) do {                                             \
    t_capture stdcap = {0};                                              \
    t_capture ftcap = {0};                                               \
    FILE *file;                                                          \
    int saved, valid = 1;                                                \
    if (redirect_begin(&file, &saved) != 0) {                             \
        fprintf(stderr, "fatal: stdout redirect failed\n"); exit(2);  \
    }                                                                    \
    stdcap.retval = printf(__VA_ARGS__);                                  \
    if (redirect_end(file, saved, &stdcap) != 0) valid = 0;               \
    if (redirect_begin(&file, &saved) != 0) {                             \
        fprintf(stderr, "fatal: stdout redirect failed\n"); exit(2);  \
    }                                                                    \
    ftcap.retval = ft_printf(__VA_ARGS__);                                \
    if (redirect_end(file, saved, &ftcap) != 0) valid = 0;                \
    compare_capture(name, stdcap, ftcap, valid);                          \
} while (0)

static int capture_ft_with_fault(enum e_fault fault, int successes,
                                 const char *format, const char *str,
                                 t_capture *cap)
{
    FILE *file;
    int saved;
    int ok;

    if (redirect_begin(&file, &saved) != 0)
        return -1;
    g_fault = fault;
    g_success_before_fail = successes;
    g_calls = 0;
    cap->retval = ft_printf(format, str);
    g_last_calls = g_calls;
    reset_fault();
    ok = redirect_end(file, saved, cap);
    return ok;
}

static void test_faults(void)
{
    t_capture cap;
    char detail[128];
    char long_string[128];

    memset(long_string, 'K', sizeof(long_string) - 1);
    long_string[sizeof(long_string) - 1] = '\0';
    if (capture_ft_with_fault(F_SHORT, 0, "%s", long_string, &cap) != 0)
        exit(2);
    snprintf(detail, sizeof(detail), "ret=%d, bytes=%ld, write calls=%d",
             cap.retval, cap.bytes, g_last_calls);
    result("partial write, full recovery", cap.retval == 127 && cap.bytes == 127 && g_last_calls > 1, detail);
    fclose(cap.file);

    if (capture_ft_with_fault(F_FAIL, 0, "%s", long_string, &cap) != 0)
        exit(2);
    snprintf(detail, sizeof(detail), "ret=%d (expected -1)", cap.retval);
    result("forced write failure immediately", cap.retval == -1, detail);
    fclose(cap.file);

    if (capture_ft_with_fault(F_FAIL, 1, "%s", long_string, &cap) != 0)
        exit(2);
    snprintf(detail, sizeof(detail), "ret=%d, bytes=%ld (expected -1)", cap.retval, cap.bytes);
    result("forced failure after short success", cap.retval == -1 && cap.bytes == 3, detail);
    fclose(cap.file);

    if (capture_ft_with_fault(F_ZERO, 0, "%s", "hello", &cap) != 0)
        exit(2);
    snprintf(detail, sizeof(detail), "ret=%d (expected -1)", cap.retval);
    result("write returns zero (no infinite loop)", cap.retval == -1, detail);
    fclose(cap.file);
}

/* Every conversion must propagate write failures up to ft_printf. */
#define FULL_TEST(name, ...) do {                                        \
    int result_value = ft_printf(__VA_ARGS__);                          \
    result(name, result_value == -1, result_value == -1                 \
        ? "ret=-1" : "expected ret=-1");                               \
} while (0)

static void test_dev_full(void)
{
    int saved;
    int fd;
    int n;
    char *null_string;

    fd = open("/dev/full", O_WRONLY);
    if (fd < 0) {
        g_skipped++;
        fprintf(stderr, YELLOW "[SKIP]" RESET " /dev/full unavailable\n");
        return;
    }
    fflush(stdout);
    saved = dup(STDOUT_FILENO);
    if (saved < 0 || dup2(fd, STDOUT_FILENO) < 0)
        exit(2);
    close(fd);
    n = 42;
    null_string = NULL;
    FULL_TEST("/dev/full: plain literal", "plain text");
    FULL_TEST("/dev/full: %%", "%%");
    FULL_TEST("/dev/full: %c", "%c", 'Z');
    FULL_TEST("/dev/full: %s", "%s", "hello");
    FULL_TEST("/dev/full: %d", "%d", -42);
    FULL_TEST("/dev/full: %i", "%i", 123);
    FULL_TEST("/dev/full: %u", "%u", UINT_MAX);
    FULL_TEST("/dev/full: %x", "%x", UINT_MAX);
    FULL_TEST("/dev/full: %X", "%X", UINT_MAX);
    FULL_TEST("/dev/full: %p", "%p", (void *)&n);
#ifdef __GLIBC__
    FULL_TEST("/dev/full: NULL %s (glibc-specific)", "%s", null_string);
    FULL_TEST("/dev/full: NULL %p", "%p", (void *)0);
#else
    (void)null_string;
#endif
    if (dup2(saved, STDOUT_FILENO) < 0)
        exit(2);
    close(saved);
    clearerr(stdout);
}

static void test_many(void)
{
    int i;
    char label[80];
    for (i = -1024; i <= 1024; i += 17) {
        snprintf(label, sizeof(label), "sweep %%d / %%x value=%d", i);
        TEST(label, "d=%d x=%x X=%X u=%u", i, (unsigned int)i,
             (unsigned int)i, (unsigned int)i);
    }
}

int main(void)
{
    int local = 42;
    char *large;
    char *null_str = NULL;
    void *null_ptr = NULL;
    size_t i;

    /* Keeps printf() output out of its stdio buffer when redirecting fd 1. */
    if (setvbuf(stdout, NULL, _IONBF, 0) != 0) {
        fprintf(stderr, "Could not disable stdout buffering\n");
        return 2;
    }
    fprintf(stderr, CYAN "\n=== ft_printf reviewer stress test ===\n" RESET);
    fprintf(stderr, "Comparing return values AND every output byte.\n");

    TEST("literal ascii", "Hello, 42 Tokyo!");
    TEST("literal percent", "100%% done");
    TEST("multiple percent", "%%%%%%");
    TEST("embedded newlines and tabs", "a\nb\tend\n");
    TEST("char ordinary", "[%c]", 'A');
    TEST("char NUL", "[%c]", 0);
    TEST("char 255", "[%c]", 255);
    TEST("char negative", "[%c]", -1);
    TEST("char multiple", "%c%c%c", 'a', 'b', 'c');
    TEST("str simple", "[%s]", "Hello");
    TEST("str empty", "[%s]", "");
    TEST("str combined", "%s|%s|%s", "a", "", "b");
    TEST("decimal zero", "[%d]", 0);
    TEST("decimal positive", "[%d]", 42);
    TEST("decimal negative", "[%d]", -42);
    TEST("decimal INT_MIN", "[%d]", INT_MIN);
    TEST("decimal INT_MAX", "[%d]", INT_MAX);
    TEST("integer min/max", "%i %i", INT_MIN, INT_MAX);
    TEST("unsigned zero", "[%u]", 0u);
    TEST("unsigned max", "[%u]", UINT_MAX);
    TEST("unsigned 10", "[%u]", 10u);
    TEST("hex zero", "[%x %X]", 0u, 0u);
    TEST("hex 15/16", "[%x %X]", 15u, 16u);
    TEST("hex 255", "[%x %X]", 255u, 255u);
    TEST("hex UINT_MAX", "[%x %X]", UINT_MAX, UINT_MAX);
    TEST("hex high bit", "[%x %X]", 0x80000000u, 0x80000000u);
    TEST("ptr stack", "[%p]", (void *)&local);
    TEST("ptr heap", "[%p]", (void *)&large);
    TEST("ptr function-like range", "[%p]", (void *)(uintptr_t)0x1234);
    TEST("mixed all", "%c;%s;%p;%d;%i;%u;%x;%X;%%",
         'Q', "ok", (void *)&local, -123, 45, 67u, 255u, 255u);
    TEST("repeated specifiers", "%d%d%d%d%d", 1, 2, 3, 4, 5);
    TEST("long literal", "abcdefghijabcdefghijabcdefghijabcdefghijabcdefghij");

#ifdef __GLIBC__
    /* These are glibc conventions, not portable ISO C test expectations. */
    TEST("glibc NULL string (nonportable)", "[%s]", null_str);
    TEST("glibc NULL pointer (implementation-defined)", "[%p]", null_ptr);
#else
    (void)null_str;
    (void)null_ptr;
    g_skipped += 2;
    fprintf(stderr, YELLOW "[SKIP]" RESET " glibc-only NULL %%s / NULL %%p comparisons\n");
#endif

    large = malloc(1024 * 1024 + 1);
    if (large == NULL) {
        fprintf(stderr, RED "allocation failed\n" RESET);
        return 2;
    }
    for (i = 0; i < 1024 * 1024; i++)
        large[i] = "aB3xyz"[i % 6];
    large[1024 * 1024] = '\0';
    TEST("1 MiB string / chunk handling", "%s", large);
    TEST("1 MiB string surrounded by text", "[%s]", large);
    free(large);

    fprintf(stderr, CYAN "\n=== deterministic numeric sweep ===\n" RESET);
    test_many();
    fprintf(stderr, CYAN "\n=== write error injection ===\n" RESET);
    test_faults();
    fprintf(stderr, CYAN "\n=== real /dev/full errors ===\n" RESET);
    test_dev_full();

    fprintf(stderr, "\n%sRESULT: %d passed / %d total; %d failed, %d skipped%s\n",
            g_failed ? RED : GREEN, g_total - g_failed, g_total,
            g_failed, g_skipped, RESET);
    if (g_failed)
        return 1;
    return 0;
}
