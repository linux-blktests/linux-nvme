/* SPDX-License-Identifier: GPL-2.0 */
#ifndef IRQ_POLL_H
#define IRQ_POLL_H

#include <linux/hrtimer.h>

struct irq_poll;
typedef int (irq_poll_fn)(struct irq_poll *, int);

struct irq_poll {
	struct list_head list;
	unsigned long state;
	int weight;
	irq_poll_fn *poll;
};

enum {
	IRQ_POLL_F_SCHED	= 0,
	IRQ_POLL_F_DISABLE	= 1,
};

extern void irq_poll_sched(struct irq_poll *);
extern void irq_poll_init(struct irq_poll *, int, irq_poll_fn *);
extern void irq_poll_complete(struct irq_poll *);
extern void irq_poll_enable(struct irq_poll *);
extern void irq_poll_disable(struct irq_poll *);

struct irq_poll_timer;
typedef int (irq_poll_timer_fn)(struct irq_poll_timer *, int budget,
				bool *done);

/*
 * Timer driven polling of an interrupt source: the interrupt is masked and
 * the poll function runs every period, or again right away when it used its
 * full budget, until it reports @done.
 */
struct irq_poll_timer {
	struct irq_poll		iop;
	struct hrtimer		timer;
	irq_poll_timer_fn	*poll;
	unsigned long		flags;
	unsigned int		irq;
	u32			period_ns;
};

extern void irq_poll_timer_init(struct irq_poll_timer *ipt, unsigned int irq,
				int weight, irq_poll_timer_fn *poll_fn);
extern void irq_poll_timer_start(struct irq_poll_timer *ipt, u32 period_ns);
extern void irq_poll_timer_stop(struct irq_poll_timer *ipt);

#endif
