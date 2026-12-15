Returns members in a range of a vector sorted set. This command is part of the experimental vector sorted set type. See [Vector Sorted Sets](../topics/zvset.md) for ordering and vector-score syntax.

By default `start` and `stop` are zero-based ranks, with negative indexes counting from the end. The ordering is lexicographic over the score vector, with member bytes breaking ties.

The command supports these modes:

* Rank ranges: the default.
* Score ranges: use `BYSCORE`; `start` and `stop` are vector score bounds.
* Lexicographical ranges: use `BYLEX`; available when all members share the same score vector.
* Reverse order: use `REV`.
* Pagination inside score and lexicographical ranges: use `LIMIT offset count`.
* `WITHSCORES`: include score vectors.

## Reply

Array: the members in the requested range, optionally with score vectors.

## Examples

```
127.0.0.1:6379> ZVADD vectors 1#2 alpha 1#3 beta 2#1 gamma
(integer) 3
127.0.0.1:6379> ZVRANGE vectors 0 -1
1) "alpha"
2) "beta"
3) "gamma"
127.0.0.1:6379> ZVRANGE vectors 1#2 1#3 BYSCORE WITHSCORES
1) "alpha"
2) "1#2"
3) "beta"
4) "1#3"
```
