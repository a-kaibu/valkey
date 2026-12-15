/*
 * Copyright (c) Valkey Contributors
 * All rights reserved.
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef SORTABLE_SCORE_H
#define SORTABLE_SCORE_H

#include "endianconv.h"
#include "serverassert.h"

#include <math.h>
#include <stdint.h>
#include <string.h>

/* Convert an IEEE 754 double to a sortable 8-byte big-endian representation.
 * Lexicographic byte comparison matches numeric order after transformation.
 * NaN has no position in a total order and would map past one of the
 * infinities; every entry point rejects it before it gets here. */
static inline uint64_t sortableScoreEncode(double score) {
    assert(!isnan(score));
    /* Collapse IEEE negative zero into positive zero: the two compare equal
     * numerically but differ in bit pattern, and equal scores must map to a
     * single tree key for score-range comparisons to match. */
    if (score == 0.0) score = 0.0;
    uint64_t bits;
    memcpy(&bits, &score, sizeof(bits));
    if (bits & (1ULL << 63)) {
        bits = ~bits;
    } else {
        bits ^= (1ULL << 63);
    }
    return htonu64(bits);
}

static inline double sortableScoreDecode(uint64_t be) {
    uint64_t bits = ntohu64(be);
    if (bits & (1ULL << 63)) {
        bits ^= (1ULL << 63);
    } else {
        bits = ~bits;
    }
    double score;
    memcpy(&score, &bits, sizeof(score));
    return score;
}

#endif
