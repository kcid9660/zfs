// SPDX-License-Identifier: CDDL-1.0
/*
 * This file and its contents are supplied under the terms of the
 * Common Development and Distribution License ("CDDL"), version 1.0.
 * You may only use this file in accordance with the terms of version
 * 1.0 of the CDDL.
 *
 * A full copy of the text of the CDDL should have accompanied this
 * source.  A copy of the CDDL is also available via the Internet at
 * https://opensource.org/license/CDDL-1.0.
 */

/*
 * Copyright (c) 2026, Rick Galliher.
 */
#include <err.h>
#include <fcntl.h>
#include <libzfs.h>
#include <unistd.h>

#define	RUNS	16

/*
 * The lowest descriptor that is free.  A descriptor that the calls below
 * keep open takes it, wherever the caller's open descriptors end.
 */
static int
lowest_free_fd(void)
{
	int fd = open("/dev/null", O_RDONLY);

	if (fd == -1)
		err(1, "open(/dev/null)");
	(void) close(fd);
	return (fd);
}

/*
 * Check that libzfs_run_process_get_stdout() keeps no descriptors when the
 * child does not exit normally.
 */
int
main(void)
{
	char *argv[] = { (char *)"sh", (char *)"-c",
	    (char *)"kill -KILL $$", NULL };
	int before = lowest_free_fd();

	for (int i = 0; i < RUNS; i++) {
		char **lines = NULL;
		int count = 0;
		int rc = libzfs_run_process_get_stdout("sh", argv, NULL,
		    &lines, &count);

		if (rc != -1)
			errx(1, "run %d returned %d, expected -1", i, rc);
	}

	int after = lowest_free_fd();
	if (after != before)
		errx(1, "descriptors leaked in %d runs: the lowest free one "
		    "was %d and is now %d", RUNS, before, after);
	return (0);
}
