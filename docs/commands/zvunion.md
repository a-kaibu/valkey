Computes the union of vector sorted sets and returns the members in the result. This command is part of the experimental vector sorted set type. See [Vector Sorted Sets](../topics/zvset.md) for ordering and vector-score syntax.

Scores are combined with `WEIGHTS` and `AGGREGATE`. `SUM` is component-wise, while `MIN` and `MAX` select whole vectors lexicographically. Keys that do not exist are treated as empty sets.

## Reply

Array: members in the union, optionally with score vectors when `WITHSCORES` is used.

## Examples

```
127.0.0.1:6379> ZVADD v1 1#2 a 2#3 b
(integer) 2
127.0.0.1:6379> ZVADD v2 3#4 a
(integer) 1
127.0.0.1:6379> ZVUNION 2 v1 v2 WITHSCORES
1) "b"
2) "2#3"
3) "a"
4) "4#6"
```
