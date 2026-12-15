Stores a range of a vector sorted set into another key. This command is part of the experimental vector sorted set type. See [Vector Sorted Sets](../topics/zvset.md) for ordering and vector-score syntax.

The source range is selected like `ZVRANGE`: ranks by default, score bounds with `BYSCORE`, or lexicographical bounds with `BYLEX`. `REV` reverses the iteration order used for selection. If the result is empty, `dstkey` is deleted.

## Reply

Integer: the number of members stored at `dstkey`.

## Examples

```
127.0.0.1:6379> ZVADD vectors 1#2 a 1#3 b 2#1 c
(integer) 3
127.0.0.1:6379> ZVRANGESTORE out vectors 0 1
(integer) 2
127.0.0.1:6379> ZVRANGE out 0 -1
1) "a"
2) "b"
```
