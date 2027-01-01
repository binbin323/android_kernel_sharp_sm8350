// SPDX-License-Identifier: GPL-2.0
#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <linux/close_range.h>
#include <sched.h>
#include <signal.h>
#include <sys/syscall.h>
#include <sys/wait.h>
#include "../kselftest.h"

#ifdef __NR_close_range
static int range(unsigned int first, unsigned int last, unsigned int flags)
{
	return syscall(__NR_close_range, first, last, flags);
}

static int unshare_child(void *arg)
{
	int fd = *(int *)arg;

	if (range(fd, UINT_MAX, CLOSE_RANGE_UNSHARE | CLOSE_RANGE_CLOEXEC))
		return 1;
	if (fcntl(fd, F_GETFD) != FD_CLOEXEC || fcntl(fd - 1, F_GETFD))
		return 1;
	if (range(fd, UINT_MAX, 0))
		return 1;
	return fcntl(fd, F_GETFD) != -1 || errno != EBADF;
}

int main(void)
{
	static _Alignas(16) char stack[65536];
	int low, high, status;
	pid_t pid;

	ksft_print_header();
	if (range(UINT_MAX, UINT_MAX, 0))
		return ksft_exit_fail_msg("empty range failed\n");
	ksft_set_plan(3);
	if (range(4, 3, 0) != -1 || errno != EINVAL ||
	    range(3, UINT_MAX, 1) != -1 || errno != EINVAL)
		ksft_exit_fail_msg("invalid range or flags accepted\n");
	ksft_test_result_pass("invalid arguments\n");

	low = open("/dev/null", O_RDONLY);
	if (low < 0 || dup2(low, 128) < 0 || dup2(low, 129) < 0)
		ksft_exit_fail_msg("cannot create test descriptors\n");
	high = 129;
	pid = clone(unshare_child, stack + sizeof(stack), CLONE_FILES | SIGCHLD,
		    &high);
	if (pid < 0 || waitpid(pid, &status, 0) != pid || !WIFEXITED(status) ||
	    WEXITSTATUS(status) || fcntl(high, F_GETFD))
		ksft_exit_fail_msg("shared descriptor table isolation failed\n");
	ksft_test_result_pass("unshare before marking close-on-exec\n");

	/* Android's posix_spawn marks all non-standard descriptors at once. */
	if (range(3, UINT_MAX, CLOSE_RANGE_CLOEXEC) ||
	    fcntl(low, F_GETFD) != FD_CLOEXEC ||
	    fcntl(high, F_GETFD) != FD_CLOEXEC ||
	    range(low, high - 1, 0) || fcntl(low, F_GETFD) != -1 ||
	    errno != EBADF || fcntl(high - 1, F_GETFD) != -1 ||
	    errno != EBADF || fcntl(high, F_GETFD) != FD_CLOEXEC)
		ksft_exit_fail_msg("sparse descriptor range failed\n");
	ksft_test_result_pass("mark to UINT_MAX and close an inclusive range\n");
	return ksft_exit_pass();
}
#else
int main(void)
{
	return ksft_exit_skip("no close_range syscall number\n");
}
#endif
