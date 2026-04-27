/* scheduler.c: PQSH Scheduler */

#include "pqsh/utils.h"
#include "pqsh/scheduler.h"
#include "pqsh/timestamp.h"

#include <errno.h>
#include <sys/wait.h>

/* Global Variables */

Scheduler PQSHScheduler = {
    .policy    = FIFO_POLICY,
    .cores     = 1,
    .timeout   = 250000,
    .event     = EVENT_INPUT,
};

/* Functions */

/**
 * Add new command to waiting queue.
 * @param   s       Pointer to Scheduler structure.
 * @param   command Command string for new Process.
 **/
void scheduler_add(Scheduler *s, const char *command) {
    /* TODO: Implement */
    Process *p = process_create(command);

    queue_push(&s->waiting, p);
    double curr_time = timestamp();
    p->arrival_time = curr_time;
}

/**
 * Display status of queues in Scheduler.
 * @param   s       Pointer to Scheduler structure.
 * @param   queue   Bitmask specifying which queues to display.
 **/

void scheduler_status(Scheduler *s, int queue) {
    size_t finished = s->finished.size;

    if (finished > 0) {
        double avg_turnaround = s->total_turnaround_time / finished;
        double avg_response   = s->total_response_time   / finished;

        printf("Running = %4lu, Waiting = %4lu, Finished = %4lu, Turnaround = %6.2lf, Response = %6.2lf\n",
               s->running.size, s->waiting.size, finished, avg_turnaround, avg_response);
    } else {
        /* match sample exactly when no finished items */
        printf("Running = %4lu, Waiting = %4lu, Finished = %4lu, Turnaround =  -nan, Response =  -nan\n",
               s->running.size, s->waiting.size, finished);
    }

    if ((queue & RUNNING)  && s->running.size  > 0) {
        printf("\nRunning Queue:\n");
        queue_dump(&s->running, stdout);
    }
    if ((queue & WAITING)  && s->waiting.size  > 0) {
        printf("\nWaiting Queue:\n");
        queue_dump(&s->waiting, stdout);
    }
    if ((queue & FINISHED) && s->finished.size > 0) {
        printf("\nFinished Queue:\n");
        queue_dump(&s->finished, stdout);
    }
}

/**
 * Schedule next process using appropriate policy.
 * @param   s       Pointer to Scheduler structure.
 **/
void scheduler_next(Scheduler *s) {
    /* TODO: Dispatch to appropriate scheduler function. */
    switch (s->policy) {
    case FIFO_POLICY: scheduler_fifo(s); break;
    case RDRN_POLICY: scheduler_rdrn(s); break;
    default:          scheduler_fifo(s); break;
    }
}

/**
 * Wait for any children and remove from queues and update metrics.
 * @param   s       Pointer to Scheduler structure.
 **/
void scheduler_wait(Scheduler *s) {
    /* TODO: Wait for any children without blocking:
     *
     *  - Remove process from queues.
     *  - Update Process metrics.
     *  - Update Scheduler metrics.
     **/

    pid_t pid;

    while ((pid = waitpid(-1, NULL, WNOHANG)) > 0) {
        Process *found = queue_remove(&s->running, pid);
        if (!found) {
            continue;
        }

        double curr_time = timestamp();
        found->end_time = curr_time;

        s->total_turnaround_time += (curr_time - found->arrival_time);
        queue_push(&s->finished, found);
    }
}

/**
 * Handle SIGALRM by setting appropriate event.
 * @param   signum  Signal number (ignored).
 **/
void scheduler_handle_sigalrm(int signum) {
    /* TODO: Add EVENT_TIMER to PQSHScheduler. */
    PQSHScheduler.event = EVENT_TIMER;
}

/**
 * Handle SIGCHLD by setting appropriate event.
 * @param   signum  Signal number (ignored).
 **/
void scheduler_handle_sigchld(int signum) {
    /* TODO: Add EVENT_CHILD to PQSHScheduler. */
    PQSHScheduler.event = EVENT_CHILD;
}

/* vim: set expandtab sts=4 sw=4 ts=8 ft=c: */
