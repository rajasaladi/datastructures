/******************************************************************************
 * Author: Rajasekhar Saladi                                                  *
 * Module: queue_array.c                                                      *
 * Description: Implements Queue Data Structure using Array.                  *
 * Created: Jul 2019                                                          *
*******************************************************************************
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <queue.h>

#define GET_ELEM_PTR(a, i, es)         ((void *)((char *)(a) + (i) * (es)))
#define GET_ELEM_PTR_AT(q, i)          GET_ELEM_PTR((q)->arr, i, (q)->elem_size)
#define GET_HEAD_ELEM_PTR(q)           GET_ELEM_PTR((q)->arr, (q)->head, (q)->elem_size)
#define GET_TAIL_ELEM_PTR(q)           GET_ELEM_PTR((q)->arr, (q)->tail, (q)->elem_size)

#define INCREMENT_WRAP(i, s)           ((++(i))%(s))
#define INCREMENT_INDEX(q, i)          INCREMENT_WRAP(i, (q)->queue_size)
#define INCREMENT_HEAD(q)              INCREMENT_WRAP((q)->head, (q)->queue_size)
#define INCREMENT_TAIL(q)              INCREMENT_WRAP((q)->tail, (q)->queue_size)

struct queue_s {
  int head;
  int tail;
  int queue_size;
  int elem_size;
  int count;
  void *arr;
};

queue_t queue_create(int queue_size, int elem_size)
{
  queue_t q;

  if (queue_size <= 0 || elem_size <= 0) return NULL;

  q = (queue_t)malloc(sizeof(struct queue_s) + queue_size * elem_size);
  if (q) {
    q->head = q->tail = 0;
    q->count = 0;
    q->queue_size = queue_size;
    q->elem_size = elem_size;
    q->arr = (void *)(q + 1);
    //printf("Queue using Array!\n");
  }

  return q;
}

void queue_destroy(queue_t q)
{
  if (q) {
    free(q);
  }

  return;
}

int queue_enqueue(queue_t q, void *data)
{
  void *tmp;

  if (!q || !data) return EBADPARM;
  if (q->queue_size == q->count) return EFULL;

  tmp = GET_TAIL_ELEM_PTR(q);
  memcpy(tmp, data, q->elem_size);
  //q->tail = (q->tail + 1) % q->queue_size;
  INCREMENT_TAIL(q);
  q->count++;

  return EOK;
}

int queue_dequeue(queue_t q, void *data)
{
  void *tmp;

  if (!q || !data) return EBADPARM;
  if (0 == q->count) return EEMPTY;

  tmp = GET_HEAD_ELEM_PTR(q);
  memcpy(data, tmp, q->elem_size);
  //q->head = (q->head + 1) % q->queue_size;
  INCREMENT_HEAD(q);
  q->count--;

  return EOK;
}

int queue_length(queue_t q)
{
  return ((q) ? q->count : 0);
}

void queue_display(queue_t q, queue_dispfn_t fn)
{
  int i, cur;

  if (!q || 0 == q->count) {
    printf("Queue is Empty!\n");
    return;
  }

  printf("[%d]: ", q->count);
  //for (cur = q->head, i = 0; i < q->count; i++, cur = (cur + 1) % q->queue_size) {
  for (cur = q->head, i = 0; i < q->count; i++, INCREMENT_INDEX(q, cur)) {
    if (fn) {
      fn(GET_ELEM_PTR_AT(q, cur));
    } else {
      printf(" %10d", *(int *)(GET_ELEM_PTR_AT(q, cur)));
    }
    if (!((i + 1) & 0x7)) {
      printf("\n");
    }
  }

  printf("\n");

  return;
}
