Removes members whose score vectors are in a score range. This command is part of the experimental vector sorted set type. See [Vector Sorted Sets](../topics/zvset.md) for ordering and vector-score syntax.

Bounds use the same vector notation as `ZVRANGEBYSCORE`, including optional exclusive bounds and infinities.

## Reply

Integer: the number of members removed.

## Examples

```
127.0.0.1:6379> ZVADD vectors 1#2 a 1#3 b 2#1 c
(integer) 3
127.0.0.1:6379> ZVREMRANGEBYSCORE vectors 1#2 1#3
(integer) 2
```
