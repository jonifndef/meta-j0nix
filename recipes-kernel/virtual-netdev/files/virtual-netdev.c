/******************************************************************************
 *
 *   Copyright (C) 2011  Intel Corporation. All rights reserved.
 *
 *   SPDX-License-Identifier: GPL-2.0-only
 *
 *****************************************************************************/

#include <linux/module.h>

static int __init virtual_netdev_init(void)
{
	pr_info("virtual_netdev World!\n");
	return 0;
}

static void __exit virtual_netdev_exit(void)
{
	pr_info("Goodbye Cruel World!\n");
}

module_init(virtual_netdev_init);
module_exit(virtual_netdev_exit);
MODULE_LICENSE("GPL");
