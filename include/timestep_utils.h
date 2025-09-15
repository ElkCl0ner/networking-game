#pragma once

#include <time.h>

struct timespec timespecAdd(struct timespec* a, struct timespec* b);
struct timespec timespecSub(struct timespec* a, struct timespec* b);

