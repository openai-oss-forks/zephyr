/*
 * SPDX-FileCopyrightText: Copyright The Zephyr Project Contributors
 * SPDX-License-Identifier: Apache-2.0
 */

#include <ksched.h>
#include "posix_core.h"

void posix_switch(void *next, void **saved)
{
	struct k_thread *old = CONTAINER_OF(saved, struct k_thread, switch_handle);
	struct k_thread *thread = next;
	posix_thread_status_t *to = thread->callee_saved.thread_status;

	if (is_thread_dummy(old)) {
		posix_main_thread_start(to->thread_idx);
		CODE_UNREACHABLE;
	}

	posix_thread_status_t *from = old->callee_saved.thread_status;
	int previous_id = from->thread_idx;

	/* The host thread keeps its stack. Finish reading it before publishing the handle. */
	__atomic_store_n(saved, old, __ATOMIC_RELEASE);
	posix_swap(to->thread_idx, previous_id);
}
