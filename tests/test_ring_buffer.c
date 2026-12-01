#include <stdio.h>
#include <assert.h>
#include "ring_buffer.h"

static void test_push_pop(void)
{
    ring_buffer_t rb;
    int32_t v = 0;

    assert(rb_init(&rb) == RB_OK);
    assert(rb_push(&rb, 42) == RB_OK);
    assert(rb_count(&rb) == 1U);
    assert(rb_pop(&rb, &v) == RB_OK);
    assert(v == 42);
    assert(rb_count(&rb) == 0U);
    printf("PASS: push_pop\n");
}

static void test_empty_reject(void) /* Verifies REQ-03 */
{
    ring_buffer_t rb;
    int32_t v = 0;

    assert(rb_init(&rb) == RB_OK);
    assert(rb_pop(&rb, &v) == RB_ERR_EMPTY);
    printf("PASS: empty_reject\n");
}

static void test_full_reject(void) /* Verifies REQ-03 */
{
    ring_buffer_t rb;
    uint32_t i;

    assert(rb_init(&rb) == RB_OK);
    for (i = 0U; i < (RB_CAPACITY - 1U); i++)
    {
        assert(rb_push(&rb, (int32_t)i) == RB_OK);
    }
    assert(rb_count(&rb) == (RB_CAPACITY - 1U));
    assert(rb_push(&rb, 999) == RB_ERR_FULL);
    printf("PASS: full_reject\n");
}

static void test_null_args(void) /* Verifies REQ-04 */
{
    ring_buffer_t rb;
    int32_t v = 0;

    assert(rb_init(NULL) == RB_ERR_NULL);
    assert(rb_push(NULL, 1) == RB_ERR_NULL);
    assert(rb_pop(NULL, &v) == RB_ERR_NULL);

    assert(rb_init(&rb) == RB_OK);
    assert(rb_pop(&rb, NULL) == RB_ERR_NULL);
    printf("PASS: null_args\n");
}

static void test_wrap_around(void) /* Verifies REQ-03 */
{
    ring_buffer_t rb;
    uint32_t round;
    uint32_t i;
    int32_t v = 0;

    assert(rb_init(&rb) == RB_OK);

    /* Fill and drain multiple times to force head and tail past capacity */
    for (round = 0U; round < 3U; round++)
    {
        for (i = 0U; i < (RB_CAPACITY - 1U); i++)
        {
            assert(rb_push(&rb, (int32_t)(round * 100U + i)) == RB_OK);
        }
        for (i = 0U; i < (RB_CAPACITY - 1U); i++)
        {
            assert(rb_pop(&rb, &v) == RB_OK);
            assert(v == (int32_t)(round * 100U + i));
        }
    }
    printf("PASS: wrap_around\n");
}

int main(void)
{
    test_push_pop();
    test_empty_reject();
    test_full_reject();
    test_null_args();
    test_wrap_around();
    printf("All ring_buffer tests passed.\n");
    return 0;
}