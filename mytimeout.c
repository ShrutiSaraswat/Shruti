#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>
#include <string.h>

static pid_t child_pgid = -1;                // process group ID of child
static volatile sig_atomic_t timed_out = 0;  // set in SIGALRM handler

static void usage(const char *prog) {
    fprintf(stderr, "Usage: %s SECONDS COMMAND [ARG...]\n", prog);
}

/* SIGALRM handler: kill the entire process group of the child */
static void alarm_handler(int sig) {
    (void)sig;  // unused
    timed_out = 1;

    if (child_pgid > 0) {
        // kill process group: negative PGID or killpg()
        // This sends SIGKILL to child and all its descendants in that group.
        kill(-child_pgid, SIGKILL);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        usage(argv[0]);
        return 2;
    }

    char *endptr = NULL;
    errno = 0;
    unsigned long t = strtoul(argv[1], &endptr, 10);
    if (errno != 0 || *endptr != '\0' || t == 0) {
        fprintf(stderr, "Invalid timeout value: %s\n", argv[1]);
        return 2;
    }
    unsigned int timeout_sec = (unsigned int)t;

    // Set up SIGALRM handler
    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = alarm_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;      // restartable syscalls may still be interrupted
    if (sigaction(SIGALRM, &sa, NULL) == -1) {
        perror("sigaction");
        return 1;
    }

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        return 1;
    }

    if (pid == 0) {
        // Child process

        // Put child in its own process group; pgid = child's pid
        if (setpgid(0, 0) == -1) {
            perror("setpgid");
            _exit(127);
        }

        // Exec the command: argv[2] is COMMAND
        execvp(argv[2], &argv[2]);

        // If we reach here, exec failed
        perror("execvp");
        _exit(127);
    }

    // Parent process

    // Child's PID is also its PGID (because of setpgid in child)
    child_pgid = pid;

    // Start the timer
    alarm(timeout_sec);

    int status;
    pid_t w;

    while ((w = waitpid(pid, &status, 0)) == -1 && errno == EINTR) {
        // Interrupted by signal (possibly SIGALRM); keep waiting
    }

    if (w == -1) {
        // Serious waitpid error
        perror("waitpid");
        return 1;
    }

    // Child has terminated now; stop the alarm if still pending
    alarm(0);

    if (timed_out) {
        // We killed it (and its process group) due to timeout
        fprintf(stderr, "Command timed out after %u seconds\n", timeout_sec);

        // exit code: Common convention is 124 for timeout
        // (GNU timeout uses 124 for timeout, 125 for internal error, 126/127 for exec issues)
        return 124;
    }

    // No timeout: propagate child's exit status
    if (WIFEXITED(status)) {
        return WEXITSTATUS(status);
    } else if (WIFSIGNALED(status)) {
        // Return 128 + signal number like many shells/tools
        return 128 + WTERMSIG(status);
    } else {
        // Some unusual case; treat as failure
        return 1;
    }
}
