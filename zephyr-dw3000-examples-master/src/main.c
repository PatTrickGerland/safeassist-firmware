/*
 * Copyright (c) 2022 Bruno Randolf <br1@einfach.org>
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

#include <dw3000_hw.h>
#include "../examples_info/examples_defines.h"

extern example_ptr example_pointer;
// extern int ds_twr_responder(void);

void test_run_info(unsigned char *data)
{
    printk("%s\n", data);
}

void main(void)
{
	printk("MAIN: 1 - start\n");
	volatile uint32_t *resetreas = (volatile uint32_t *)0x40000400;
	printk("RESETREAS=0x%08x\n", (unsigned int)*resetreas);
	*resetreas = 0xFFFFFFFF;
	k_msleep(50);

	printk("DW3000 Examples on %s\n", CONFIG_BOARD);
	k_msleep(50);

	printk("MAIN: 2 - before hw_init\n");
	k_msleep(50);
	dw3000_hw_init();

	printk("MAIN: 3 - before hw_reset\n");
	k_msleep(50);
	dw3000_hw_reset();

	printk("MAIN: 4 - before build_examples\n");
	k_msleep(50);
	build_examples();
	printk("MAIN: 5 - ptr=%p\n", example_pointer);
	k_msleep(50);
	printk("MAIN: 5b - after sleep\n");  
	k_msleep(50);

	printk("MAIN: 6 - direct call\n");
	k_msleep(50);
	example_pointer();
}