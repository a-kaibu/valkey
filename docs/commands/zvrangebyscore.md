Returns members whose score vectors are in a score range. This command is part of the experimental vector sorted set type. See [Vector Sorted Sets](../topics/zvset.md) for ordering and vector-score syntax.

This command is a compatibility form of `ZVRANGE key min max BYSCORE`. Bounds use vector notation, optional `(` for exclusivity, scalar infinities expanded across dimensions, or bare `-`/`+` for unbounded sides.

## Reply

Array: members in the score range, optionally with score vectors.

## Examples

```
127.0.0.1:6379> ZVADD vectors 1#2 a 1#3 b 2#1 c
(integer) 3
127.0.0.1:6379> ZVRANGEBYSCORE vectors 1#2 1#3
1) "a"
2) "b"
```
