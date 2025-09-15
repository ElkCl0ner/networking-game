#include "timestep_utils.h"

struct timespec timespecAdd(struct timespec* a, struct timespec* b)
{
    struct timespec out;
    out.tv_sec = a->tv_sec + b->tv_sec;
    out.tv_nsec = a->tv_nsec + b->tv_nsec;
    if (out.tv_nsec >= 1000000000)
    {
        out.tv_sec++;
        out.tv_nsec -= 1000000000;
    }
    return out;
}

struct timespec timespecSub(struct timespec* a, struct timespec* b)
{
    struct timespec out;
    if ((a->tv_nsec - b->tv_nsec) < 0) {
        out.tv_sec  = a->tv_sec - b->tv_sec - 1;
        out.tv_nsec = 1000000000 + a->tv_nsec - b->tv_nsec;
    } else {
        out.tv_sec  = a->tv_sec - b->tv_sec;
        out.tv_nsec = a->tv_nsec - b->tv_nsec;
    }
    return out;
}

