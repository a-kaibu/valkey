---
title: "Vector Sorted Sets"
description: >
    Introduction to the experimental ZVSET data type
---

ZVSET is an experimental vector sorted set type. Like a sorted set, it stores
unique members in sorted order. Unlike a sorted set, every member is associated
with a vector of double-precision floating point scores instead of one scalar
score.

A vector score is written as dimensions separated by `#`:

```
1#2#3.5
```

All members in one ZVSET key must have the same number of dimensions. The first
inserted member determines the dimension count for that key. Dimensions must
be in the range 1 through 255.

## Ordering

ZVSET compares score vectors lexicographically from left to right:

1. `score[0]`
2. `score[1]`, and following dimensions in order
3. the member bytes when all dimensions are equal

For example, `1#3` sorts before `1#4`, and `1#3` sorts before `2#0`. If two
members have exactly the same vector, their member names determine the order.
`NaN` is rejected and negative zero is normalized to positive zero.

## Basic use

```
127.0.0.1:6379> ZVADD vectors 1#2 alpha 2#1 beta 1#3 gamma
(integer) 3
127.0.0.1:6379> ZVRANGE vectors 0 -1 WITHSCORES
1) "alpha"
2) "1#2"
3) "gamma"
4) "1#3"
5) "beta"
6) "2#1"
127.0.0.1:6379> ZVSCORE vectors alpha
"1#2"
127.0.0.1:6379> ZVMSCORE vectors alpha beta missing
1) "1#2"
2) "2#1"
3) (nil)
```

`ZVRANGE` supports rank, score, and lexicographical ranges with the `BYSCORE`
and `BYLEX` options, similarly to `ZRANGE`. Score range bounds use vector
notation. Scalar `-inf` and `+inf` bounds are expanded to all dimensions, so
they can be used without knowing the dimension count.

## Related commands

The experimental API includes analogues of the common sorted-set operations:

- addition, removal, cardinality, lookup, rank, and increment:
  `ZVADD`, `ZVREM`, `ZVCARD`, `ZVSCORE`, `ZVMSCORE`, `ZVRANK`,
  `ZVREVRANK`, `ZVINCRBY`
- range and removal operations: `ZVRANGE`, `ZVCOUNT`, `ZVLEXCOUNT`,
  `ZVRANGESTORE`, `ZVREMRANGEBYRANK`, `ZVREMRANGEBYSCORE`,
  `ZVREMRANGEBYLEX`
- pop operations: `ZVPOPMIN`, `ZVPOPMAX`, `ZVMPOP`, `BZVPOPMIN`,
  `BZVPOPMAX`, `BZVMPOP`
- set operations: `ZVUNION`, `ZVUNIONSTORE`, `ZVINTER`, `ZVINTERSTORE`,
  `ZVDIFF`, `ZVDIFFSTORE`, `ZVINTERCARD`
- scanning and random access: `ZVSCAN`, `ZVRANDMEMBER`
- experimental filtered scans: `ZVQUERY`

Compatibility forms such as `ZVREVRANGE`, `ZVRANGEBYSCORE`, and
`ZVREVRANGEBYSCORE` are also available.

## `ZVQUERY` limitations

`ZVQUERY` is a filtered scan, not a multidimensional secondary index. Because
members are ordered lexicographically, only filters on dimension zero can use
the ordering to narrow the scan. Filters on later dimensions are checked while
scanning that range, so a selective filter on a non-leading dimension may still
scan most or all of the key.

## Experimental status

This data type is part of a proof of concept. Its command syntax, module API,
memory representation, RDB type assignment, and performance tradeoffs are not
final. It should not be used for production data.
