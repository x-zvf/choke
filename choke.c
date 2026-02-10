/* choke.c v1.0.1 - slow down pipes. see ./LICENSE */
#include <time.h>
#include <unistd.h>

#define FLAG_IMPLEMENTATION
#include "flag.h"

#define MIN(a, b) ((a < b) ? a : b)
#define MAX(a, b) ((a > b) ? a : b)

#define BUFSZ 1024 * 1024
char buf[BUFSZ];

void usage(FILE *stream) {
    fprintf(stream, "Usage: cat foo | choke [OPTIONS] | someprog \n");
    fprintf(stream, "OPTIONS:\n");
    flag_print_options(stream);
}

size_t jitter(size_t middle, size_t maxDelta) {
    if (!maxDelta)
        return middle;
    ssize_t randVal = (rand() % (2 * maxDelta)) - maxDelta;
    ssize_t calc = middle + randVal;
    size_t res = MAX(1, calc);
    return res;
}

int main(int argc, char **argv) {
    size_t *readSize = flag_size("s", 1, "Read Size in bytes");
    size_t *delayMs = flag_size("d", 0, "delay between writes, in ms");
    size_t *sizeJitter = flag_size("j", 0, "Jitter the size by +- bytes");
    size_t *delayJitter = flag_size("J", 0, "Jitter the delay by +- ms");
    bool *help =
        flag_bool("h", false, "Print this help to stdout and exit with 0");

    srand(time(NULL));

    if (!flag_parse(argc, argv)) {
        usage(stderr);
        flag_print_error(stderr);
        exit(1);
    }

    if (*help) {
        usage(stdout);
        exit(0);
    }

    *readSize = MAX(1, *readSize);
    *readSize = MIN(*readSize, sizeof(buf));

    size_t n, crs, cdms;
    while (crs = jitter(*readSize, *sizeJitter),
           (n = read(STDIN_FILENO, buf, MAX(crs, BUFSZ))) > 0) {
        if (*delayMs > 0) {
            cdms = jitter(*delayMs, *delayJitter);
            usleep(1000 * cdms);
        }
        write(STDOUT_FILENO, buf, n);
    }
}
