Returns members in reverse vector order. This command is part of the experimental vector sorted set type. See [Vector Sorted Sets](../topics/zvset.md) for ordering and vector-score syntax.

This command is a compatibility form of `ZVRANGE key start stop REV`. `start` and `stop` are indexes in the reverse ordering, so `0` is the member with the greatest vector.

## Reply

Array: members in reverse order, optionally with score vectors.

## Examples

```
127.0.0.1:6379> ZVADD vectors 1#2 a 2#3 b
(integer) 2
127.0.0.1:6379> ZVREVRANGE vectors 0 -1
1) "b"
2) "a"
```
