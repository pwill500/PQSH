/* scheduler_rdrn.c: PQSH Round Robin Scheduler */

#include "pqsh/utils.h"
#include "pqsh/scheduler.h"
#include "pqsh/timestamp.h"

#include <assert.h>

/**
 * Schedule next process using round robin policy:
 *
 *  1. If there no waiting processes, then do nothing.
 *
 *  2. Move one process from front of running queue and place in back of
 *  waiting queue.
 *
 *  3. Move one process from front of waiting queue and place in back of
 *  running queue.
 *
 * @param   s       Scheduler structure
 **/
void scheduler_rdrn(Scheduler *s) {

    /* TODO: Implement Round Robin Policy */
    size_t nrun = s->running.size;
    for (size_t i = 0; i < nrun; i++) {
        Process *p = queue_pop(&s->running);
        if (p) {
            (void)process_pause(p);
            queue_push(&s->waiting, p);
        }
    }

    while (s->running.size < s->cores && s->waiting.size > 0) {
        Process *next = queue_pop(&s->waiting);
        if (!next) break;

        if (next->pid == 0) {
            if (!process_start(next)) {

                queue_push(&s->finished, next);
                continue;
            }
            s->total_response_time += (next->start_time - next->arrival_time);
        } else {
            (void)process_resume(next);
        }

        queue_push(&s->running, next);
    }
}



/* vim: set expandtab sts=4 sw=4 ts=8 ft=c: */
