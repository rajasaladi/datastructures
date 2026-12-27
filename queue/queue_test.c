/******************************************************************************
 * Author: Rajasekhar Saladi                                                  *
 * Module: queue_test.c                                                       *
 * Description: Implements Test module to test Queue Data Structure.          *
 * Created: Jul 2019                                                          *
*******************************************************************************
*/
#include <stdio.h>
#include "queue.h"

//static void queue_test_display(void *p)
//{
//  printf(" %10d", *(int *)p);
//}

static void queue_test_empty_queue(queue_t q)
{
  int elem;

  while (!queue_dequeue(q, (void *)&elem))
    ;

  return;
}

static int queue_test_zero_queue_size()
{
  int test_status;
  queue_t q;

  /*
   * Setting it to failed. Set it to zero in case of success.
   * That way setting is done only in one place.
  */
  test_status = 1;

  /* Check 1: Zero size queue */
  printf("sanity.1: Checking queue of size zero\n");

  printf("Creating a queue of size 0..\n");
  q = queue_create(0, sizeof(int));
  if (q) {
    printf("Failed: Created queue with 0 size, expected to return NULL..\n");
  } else {
    /* Pass */
    test_status = 0;
    printf("Queue create check with zero size pass!\n");
  }

  /* Note: queue APIs should be able to handle NULL queue */
  queue_test_empty_queue(q);
  printf("Destroying queue..\n");
  queue_destroy(q);

  if (!test_status) {
    printf("Test passed successfully!\n");
  }

  /* Adding extra new line for better look of the test output */
  printf("\n");

  return test_status;
}

static int queue_test_zero_element_size()
{
  int test_status;
  queue_t q;

  /*
   * Setting it to failed. Set it to zero in case of success.
   * That way setting is done only in one place.
  */
  test_status = 1;

  /* Check 2: Zero size element */
  printf("sanity.2: Checking queue of element size zero\n");

  printf("Creating a queue of element size 0..\n");
  q = queue_create(1, 0);
  if (q) {
    printf("Failed: Created queue with 0 element size, expected to return NULL..\n");
  } else {
    /* Pass */
    test_status = 0;
    printf("Queue create check with zero element size pass!\n");
  }

  /* Note: queue APIs should be able to handle NULL queue */
  queue_test_empty_queue(q);
  printf("Destroying queue..\n");
  queue_destroy(q);

  if (!test_status) {
    printf("Test passed successfully!\n");
  }

  /* Adding extra new line for better look of the test output */
  printf("\n");

  return test_status;
}

static int queue_test_queue_size_one()
{
  int test_status;
  int res, val;
  queue_t q;

  /*
   * Setting it to failed. Set it to zero in case of success.
   * That way setting is done only in one place.
  */
  test_status = 1;

  /* Check 3: Create a queue of size 1 and push and pop 2 elements and check */
  printf("sanity.3: Checking queue of size 1\n");

  val = 1;
  printf("Creating a queue of size 1..\n");
  q = queue_create(1, sizeof(int));
  if (!q) {
    printf("Failed: Unable to create queue..\n");
  } else if (EOK != (res = queue_enqueue(q, &val))) {
    printf("Failed: Unable to push element.. err=%d\n", res);
  } else if (EFULL != (res = queue_enqueue(q, &val))) {
    printf("Failed: Rcvd other than EFULL on pushing second element to queue of size 1..%d\n", res);
  } else if (EOK != (res = queue_dequeue(q, &val))) {
    printf("Failed: Unable to pop element.. err=%d\n", res);
  } else if (EEMPTY != (res = queue_dequeue(q, &val))) {
    printf("Failed: Rcvd other than EEMPTY on popping second element from queue of size 1..%d\n", res);
  } else {
    /* Pass */
    test_status = 0;
    printf("Queue sanity check with size one pass!\n");
  }

  /* Note: queue APIs should be able to handle NULL queue */
  queue_test_empty_queue(q);
  printf("Destroying queue..\n");
  queue_destroy(q);

  if (!test_status) {
    printf("Test passed successfully!\n");
  }

  /* Adding extra new line for better look of the test output */
  printf("\n");

  return test_status;
}

/* Test Description: Verify 1000 enqueues then followed by 1000 deqeues */
static int queue_test_1000_enqueue_1000_dequeue()
{
  int i, k, elem, res, test_status = 0; /* SUCCESS */
  queue_t q;

  printf("Queue Test 1: Verify 1000 enqueues then followed by 1000 dequeues\n");

  printf("Creating a queue of size 1000..\n");
  q = queue_create(1000, sizeof(int));
  if (!q) {
    printf("Failed: Unable to create queue. Exiting test..\n");
    return 1;
  }

  printf("Inserting 1000 entries..\n");
  for (i = 1; i <= 1000; i++) {
    if ((res = queue_enqueue(q, (void *)&i))) {
      printf("Queue is full at %d (err=%d)\n", i, res);
      break;
    }
  }

  //queue_display(q, queue_test_display);

  /* Dequeue only the entries enqueued, hence starting with no. of elements(k) = i - 1.
   * This is in case, queue was full before pushing all 1000 entries
  */
  k = i - 1;
  printf("Deleting %d entries..\n", k);
  for (i = 1; i <= k; i++) {
    if ((res = queue_dequeue(q, (void *)&elem))) {
      printf("Failed at %d. Queue is Empty! when not expected (err=%d)\n", i, res);
      test_status = 1;
      break;
    }
    if (i != elem) {
      printf("Failed at %d. Received %d but expected %d\n", i, elem, i);
      test_status = 1;
      break;
    }
  }

  //queue_display(q, queue_test_display);
  queue_test_empty_queue(q);
  printf("Destroying queue..\n");
  queue_destroy(q);

  if (!test_status) {
    printf("Test passed successfully!\n");
  }

  /* Adding extra new line for better look of the test output */
  printf("\n");

  return test_status;
}

/* Test Description: Verify enqueue followed by dequeue 1000 times
 *   Note: Also tests wrap around test scenario as queue size < 1000
*/
static int queue_test_enqueue_dequeue_1000()
{
  int i, elem, res, test_status = 0; /* SUCCESS */
  queue_t q;

  printf("Queue Test 2: Verify enqueue followed by dequeue 1000 times\n");

  printf("Creating a queue of size 10..\n");
  q = queue_create(10, sizeof(int));
  if (!q) {
    printf("Failed: Unable to create queue. Exiting test..\n");
    return 1;
  }

  for (i = 1; i <= 1000; i++) {
    if ((res = queue_enqueue(q, (void *)&i))) {
      printf("Queue test failed at %d. Queue is Full, when not expected! (err=%d)\n", i, res);
      test_status = 1;
      break;
    }
    //queue_display(q, queue_test_display);
    if ((res = queue_dequeue(q, (void *)&elem))) {
      printf("Queue test failed at %d. Queue is Empty, when not expected! (err=%d)\n", i, res);
      test_status = 1;
      break;
    }
    if (i != elem) {
      printf("Queue test failed at %d. Recieved %d but expected %d\n", i, elem, i);
      test_status = 1;
      break;
    }
  }

  //queue_display(q, queue_test_display);
  queue_test_empty_queue(q);
  printf("Destroying queue..\n");
  queue_destroy(q);

  if (!test_status) {
    printf("Test passed successfully!\n");
  }

  /* Adding extra new line for better look of the test output */
  printf("\n");

  return test_status;
}

/* Test 0: Sanity tests */
static int queue_test_sanity() {
  int test_status;

  test_status = 0;
  test_status |= queue_test_zero_queue_size();
  test_status |= queue_test_zero_element_size();
  test_status |= queue_test_queue_size_one();

  return test_status;
}

int main()
{
  int test_status;

  /* Test 0: Sanity tests */
  test_status = queue_test_sanity();

  /* Test 1: Verify 1000 enqueues then followed by 1000 dequeues */
  test_status |= queue_test_1000_enqueue_1000_dequeue();

  /* Test 2: Verify enqueue followed by dequeue 1000 times */
  test_status |= queue_test_enqueue_dequeue_1000();

  return test_status;
}
