/* process.c: PQSH Process */

#include "pqsh/utils.h"
#include "pqsh/process.h"
#include "pqsh/timestamp.h"

#include <errno.h>
#include <limits.h>
#include <signal.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>

/**
 * Create new process structure given command.
 * @param   command     String with command to execute.
 * @return  Pointer to new process structure
 **/
Process *process_create(const char *command) {
    /* TODO: Implement */
    Process *p = calloc(1, sizeof(Process));

    if (p) {
        strncpy(p->command, command, sizeof(p->command) - 1);
        p->command[sizeof(p->command) - 1] = '\0';
        p->pid = 0;
        p->arrival_time = 0;
        p->start_time = 0;
        p->end_time = 0;
    }

    return p;
}

/**
 * Start process by forking and executing the command.
 * @param   p           Pointer to Process structure.
 * @return  Whether or not starting the process was successful
 **/
bool process_start(Process *p) {
    /* TODO: Implement */

    pid_t pid = fork();
    if (pid == -1) {
        perror("Fork failed");
        return false;
    }

    int i = 0;

    if (pid == 0) {
        char *argv[MAX_ARGUMENTS] = {0};
        char* command = p->command;

        for (char *token = strtok(command, " "); token; token = strtok(NULL, " ")) {
            argv[i++] = token;
        }
        argv[i] = NULL;

        execvp(argv[0], argv);
        _exit(1);
    }

    else {
        p->pid = pid;
        // Update timestamp
        p->start_time = timestamp();
        return true;
    }

    // Return based on whether or not starting the process was successful
    
}

/**
 * Pause process by sending it the appropriate signal.
 * @param   p           Pointer to Process structure.
 * @return  Whether or not sending the signal was successful.
 **/
bool process_pause(Process *p) {
    /* TODO: Implement */

    int status = kill(p->pid, SIGSTOP);

    if (status == -1) {
        perror("Kill Failed");
        return false;
    }
    else {
        return true;
    }
}

/**
 * Resume process by sending it the appropriate signal.
 * @param   p           Pointer to Process structure.
 * @return  Whether or not sending the signal was successful.
 **/
bool process_resume(Process *p) {
    /* TODO: Implement */

    int status = kill(p->pid, SIGCONT);

    if (status == -1) {
        perror("Kill Failure");
        return false;
    }
    else {
        return true;
    }
}

/* vim: set expandtab sts=4 sw=4 ts=8 ft=c: */
