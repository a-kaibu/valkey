Computes the difference between the first vector sorted set and every following vector sorted set, and returns the members in the result. This command is part of the experimental vector sorted set type. See [Vector Sorted Sets](../topics/zvset.md) for ordering and vector-score syntax.

Keys that do not exist are treated as empty sets. All non-empty input keys must have the same number of vector dimensions. With `WITHSCORES`, the reply includes the score vectors of the resulting members.

## Reply

Array: the members in the difference, optionally with score vectors.

## Examples

```
127.0.0.1:6379> ZVADD v1 1#2 a 2#3 b 3#4 c
(integer) 3
127.0.0.1:6379> ZVADD v2 2#3 b
(integer) 1
127.0.0.1:6379> ZVDIFF 2 v1 v2
1) "a"
2) "c"
```
