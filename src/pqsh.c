/* pqsh.c: Process Queue Shell */

#include "pqsh/utils.h"
#include "pqsh/options.h"
#include "pqsh/scheduler.h"

#include <errno.h>
#include <signal.h>
#include <string.h>
#include <sys/time.h>
#include <sys/types.h>

/* Global Variables */

extern Scheduler PQSHScheduler;

/* Help Message */

void help() {
    printf("Commands:\n");
    printf("  add    command    Add command to waiting queue.\n");
    printf("  status [queue]    Display status of specified queue (default is all).\n");
    printf("  help              Display help message.\n");
    printf("  exit|quit         Exit shell.\n");
}

/* Main Execution */

int main(int argc, char *argv[]) {
    Scheduler *s = &PQSHScheduler;

    /* TODO: Parse command line options */

    s->running  = (Queue){0};
    s->waiting  = (Queue){0};
    s->finished = (Queue){0};
    if(!parse_command_line_options(argc, argv, s))
    {
        help(argv);
        return EXIT_FAILURE;
    }
    /* TODO: Register signal handlers */
    signal(SIGALRM, scheduler_handle_sigalrm);
    signal(SIGCHLD, scheduler_handle_sigchld);

    signal(SIGALRM, scheduler_handle_sigalrm);
    signal(SIGCHLD, scheduler_handle_sigchld);


    siginterrupt(SIGALRM, 1);
    siginterrupt(SIGCHLD, 1);
    
    /* TODO: Start timer interrupt */
    struct itimerval interval = {
    .it_interval = { .tv_sec = 0, .tv_usec = s->timeout },
    .it_value    = { .tv_sec = 0, .tv_usec = s->timeout },
    };
    if (setitimer(ITIMER_REAL, &interval, NULL) < 0) {
        perror("error with timer");
        return EXIT_FAILURE;
    }

    /* TODO: Process shell commands */
    while (!feof(stdin)) {
        char command[BUFSIZ]  = "";
        char argument[BUFSIZ] = "";

        printf("\nPQSH> ");

        while (!fgets(command, BUFSIZ, stdin) && !feof(stdin)) {
            /* TODO: Check events */
            while (s->event == EVENT_TIMER || s->event == EVENT_CHILD) {
                if (s->event == EVENT_TIMER) {
                    scheduler_next(s);   /* RR/FIFO tick */
                } else { /* EVENT_CHILD */
                    scheduler_wait(s);   /* reap and update metrics */
                }
                s->event = EVENT_INPUT;
            }
        }

        chomp(command);

        if (streq(command, "help")) {
            help();
        } else if (streq(command, "exit") || streq(command, "quit")) {
            while (s->finished.size > 0) {
                Process *p = queue_pop(&s->finished);
                free(p);
            }
            break;
        } else if (sscanf(command, "add %[^\t\n]", argument) == 1) {
            scheduler_add(s,argument);
            printf("Added process \"%s\" to waiting queue.\n",argument);
            fflush(stdout);


        }  
        else if (streq(command, "status") || sscanf(command, "status %[^\t\n]", argument) == 1) {
            int mask = RUNNING | WAITING | FINISHED;   /* default: show all */
            if (sscanf(command, "status %[^\t\n]", argument) == 1) {
                mask = 0;                              /* rebuild from words */
                if (strstr(argument, "running"))  mask |= RUNNING;
                if (strstr(argument, "waiting"))  mask |= WAITING;
                if (strstr(argument, "finished")) mask |= FINISHED;
            }
            scheduler_status(s, mask);
        }

            

        else if (strlen(command)) {
            printf("Unknown command: %s\n", command);
        }
    }

    return EXIT_SUCCESS;
}

/* vim: set expandtab sts=4 sw=4 ts=8 ft=c: */
