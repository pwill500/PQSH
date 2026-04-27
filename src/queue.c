/* queue.c: PQSH Queue */

#include "pqsh/utils.h"
#include "pqsh/queue.h"
#include "pqsh/timestamp.h"

#include <assert.h>
#include <sys/types.h>

/**
 * Push process to back of queue.
 * @param q     Pointer to Queue structure.
 **/
void queue_push(Queue *q, Process *p) {
    /* TODO: Implement */
    

    if (q->head == NULL) {
        q->head = p;
    }
    else {
        q->tail->next = p;
    }

    p->next = NULL;
    q->tail = p;
    q->size++;

}

/**
 * Pop process from front of queue.
 * @param q     Pointer to Queue structure.
 * @return  Process from front of queue.
 **/
Process * queue_pop(Queue *q) {
    if (!q || !q->head) {
        return NULL;
    }

    Process *p = q->head;
    q->head = p->next;
    if (!q->head) {
        q->tail = NULL;
    }

    p->next = NULL;
    q->size -= 1;
    return p;
}

/**
 * Remove and return process with specified pid.
 * @param q     Pointer to Queue structure.
 * @param pid   Pid of process to return.
 * @return  Process from Queue with specified pid.
 **/
Process * queue_remove(Queue *q, pid_t pid) {
    if (!q || !q->head) {
        return NULL;
    }

    Process *prev = NULL;
    Process *curr = q->head;

    while (curr) {
        if (curr->pid == pid) {
            if (prev) {
                prev->next = curr->next;
            } else {
                q->head = curr->next;
            }
            if (curr == q->tail) {
                q->tail = prev;
            }
            curr->next = NULL;
            q->size -= 1;
            return curr;
        }
        prev = curr;
        curr = curr->next;
    }

    return NULL;
}

/**
 * Dump the contents of the Queue to the specified stream.
 * @param q     Queue structure.
 * @param fs    Output file stream.
 **/
void queue_dump(Queue *q, FILE *fs) {
    /* header line using the same widths as the data rows */
    fprintf(fs, "%9s %-30s %-13s %-13s %-13s\n",
            "PID", "COMMAND", "ARRIVAL", "START", "END");

    Process* n = q->head;

    for (int i = 0; n!= NULL && i < q->size; i++) {
        fprintf(fs, "%9.2d %-30s %-13.2f %-13.2f %-13.2f\n",
                n->pid, n->command,
                n->arrival_time, n->start_time, n->end_time);
                n = n->next;
    }
}

/* vim: set expandtab sts=4 sw=4 ts=8 ft=c: */
