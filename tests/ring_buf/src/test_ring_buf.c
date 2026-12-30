/*
 * Ring Buffer Module - Homework Test Skeleton
 *
 * test_fresh_state is provided as a worked example. Fill in the remaining
 * 7 ZTEST bodies according to TEST_SPEC.md. Stubs call ztest_test_skip()
 * so the binary builds and runs cleanly before each test is implemented.
 *
 * Run:
 *   west twister -T tests/ring_buf -p native_sim
 */

#include <zephyr/ztest.h>
#include <errno.h>

#include "ring_buf.h"

#define RB_INITIAL_CAPACITY 4

/*
 * Shared before hook: every suite reinitialises the ring buffer with a
 * capacity of 4 so tests start from a clean, known state. Capacity 4 is
 * enough to exercise FIFO order (push 1, 2, 3) and overflow (full at 4).
 */
static void before(void *f)
{
	ARG_UNUSED(f);
	rb_init(RB_INITIAL_CAPACITY);
}

/*
 * ============================================================================
 * Test Suite: ring_buf_init
 *
 * Initial state and re-initialization behaviour.
 * ============================================================================
 */
ZTEST_SUITE(ring_buf_init, NULL, NULL, before, NULL, NULL);

/* PROVIDED — study this test before writing the rest. */
ZTEST(ring_buf_init, test_fresh_state)
{
	zassert_true(rb_is_empty(), "Fresh buffer must be empty");
	zassert_equal(rb_count(), 0, "Fresh buffer count must be 0");
}

ZTEST(ring_buf_init, test_reinit_clears_state)
{
	zassume_ok(rb_push(99), "Push should succeed.");

	rb_init(RB_INITIAL_CAPACITY);
	zassert_true(rb_is_empty(), "Buffer must be empty after reinit");
	zassert_equal(rb_count(), 0, "Buffer count must be 0 after reinit");
}

/*
 * ============================================================================
 * Test Suite: ring_buf_push_pop
 *
 * Single push/pop round-trip, FIFO order, full error path.
 * ============================================================================
 */
ZTEST_SUITE(ring_buf_push_pop, NULL, NULL, before, NULL, NULL);

ZTEST(ring_buf_push_pop, test_single_push_pop)
{
	int toPushValue = 42;
	int v;
	zassert_ok(rb_push(toPushValue), "Push must succeed.");
	zassert_ok(rb_pop(&v), "Pop must succeed.");
	zassert_equal(v, toPushValue, "Popped value must match pushed value");
	zassert_true(rb_is_empty(), "Buffer must be empty after pop");
}

ZTEST(ring_buf_push_pop, test_fifo_order)
{
	for (int valueToPush = 1; valueToPush < RB_INITIAL_CAPACITY; valueToPush++)
	{
		zassert_ok(rb_push(valueToPush), "Push must succeed.");
	}

	for (int pushedValue = 1; pushedValue < RB_INITIAL_CAPACITY; pushedValue++)
	{
		int poppedValue;
		zassert_ok(rb_pop(&poppedValue), "Pop must succeed.");
		zassert_equal(poppedValue, pushedValue, "Popped value must match pushed value");
	}

	zassert_true(rb_is_empty(), "Buffer must be empty after pops");
}

ZTEST(ring_buf_push_pop, test_push_full_returns_enospc)
{
	for (int valueToPush = 1; valueToPush <= RB_INITIAL_CAPACITY; valueToPush++)
	{
		zassert_ok(rb_push(valueToPush), "Push must succeed.");
	}

	zassume_equal(rb_count(), RB_INITIAL_CAPACITY, "Buffer count should be equal to capacity after all the pushes");
	zassert_equal(rb_push(99), -ENOSPC, "Push must fail with -ENOSPC when buffer is full");
	zassert_equal(rb_count(), RB_INITIAL_CAPACITY, "Buffer count must be equal to capacity after failed push");
}

/*
 * ============================================================================
 * Test Suite: ring_buf_boundaries
 *
 * Peek semantics and NULL-pointer boundary conditions.
 * ============================================================================
 */
ZTEST_SUITE(ring_buf_boundaries, NULL, NULL, before, NULL, NULL);

ZTEST(ring_buf_boundaries, test_peek_does_not_consume)
{
	int pushedValue = 7;
	rb_push(pushedValue);
	int v = 0;
	zassert_ok(rb_peek(&v), "Peek must succeed.");
	zassert_equal(v, pushedValue, "Peeked value must match pushed value");
	v = 0;
	zassert_ok(rb_peek(&v), "Peek must succeed.");
	zassert_equal(v, pushedValue, "Peeked value must match pushed value");
	zassert_equal(rb_count(), 1, "Buffer count must still be 1 after peeks");
}

ZTEST(ring_buf_boundaries, test_pop_null_returns_einval)
{
	zassert_equal(rb_pop(NULL), -EINVAL, "Pop must fail with -EINVAL when given NULL");
}

ZTEST(ring_buf_boundaries, test_is_full_after_fill)
{
	for (int valueToPush = 1; valueToPush <= RB_INITIAL_CAPACITY; valueToPush++)
	{
		zassert_ok(rb_push(valueToPush), "Push must succeed.");
	}
	zassert_true(rb_is_full(), "Buffer must be full after pushing to capacity");
	zassert_equal(rb_count(), RB_INITIAL_CAPACITY, "Buffer count must be equal to capacity after fill");
}
