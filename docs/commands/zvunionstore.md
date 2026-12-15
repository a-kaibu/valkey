Computes the union of vector sorted sets and stores the result at `dstkey`. This command is part of the experimental vector sorted set type. See [Vector Sorted Sets](../topics/zvset.md) for ordering and vector-score syntax.

Scores are combined with `WEIGHTS` and `AGGREGATE`. `SUM` is component-wise, while `MIN` and `MAX` select whole vectors lexicographically. Keys that do not exist are treated as empty sets. If the result is empty, `dstkey` is deleted.

## Reply

Integer: the number of members stored at `dstkey`.

## Examples

```
127.0.0.1:6379> ZVADD v1 1#2 a 2#3 b
(integer) 2
127.0.0.1:6379> ZVADD v2 3#4 a
(integer) 1
127.0.0.1:6379> ZVUNIONSTORE out 2 v1 v2
(integer) 2
```
