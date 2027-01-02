/* SPDX-License-Identifier: GPL-2.0-only */
#ifndef _LINUX_QBT_FD_NOTIFIER_H
#define _LINUX_QBT_FD_NOTIFIER_H

#include <linux/notifier.h>
#include <linux/types.h>

#if IS_ENABLED(CONFIG_MSM_QBT_HANDLER)
int qbt_fd_notifier_register(struct notifier_block *nb);
int qbt_fd_notifier_unregister(struct notifier_block *nb);
bool qbt_fd_is_enabled(void);
#else
static inline int qbt_fd_notifier_register(struct notifier_block *nb)
{
	return 0;
}

static inline int qbt_fd_notifier_unregister(struct notifier_block *nb)
{
	return 0;
}

static inline bool qbt_fd_is_enabled(void)
{
	return false;
}
#endif

#endif /* _LINUX_QBT_FD_NOTIFIER_H */
