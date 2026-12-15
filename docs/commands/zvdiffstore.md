Computes the difference between the first vector sorted set and every following vector sorted set, and stores the result at `dstkey`. This command is part of the experimental vector sorted set type. See [Vector Sorted Sets](../topics/zvset.md) for ordering and vector-score syntax.

Keys that do not exist are treated as empty sets. If the result is empty, `dstkey` is deleted. All non-empty input keys must have the same vector dimensions.

## Reply

Integer: the number of members stored at `dstkey`.

## Examples

```
127.0.0.1:6379> ZVADD v1 1#2 a 2#3 b
(integer) 2
127.0.0.1:6379> ZVADD v2 1#2 a
(integer) 1
127.0.0.1:6379> ZVDIFFSTORE out 2 v1 v2
(integer) 1
127.0.0.1:6379> ZVRANGE out 0 -1 WITHSCORES
1) "b"
2) "2#3"
```
