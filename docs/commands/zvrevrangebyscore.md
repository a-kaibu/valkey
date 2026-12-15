Returns members in a reverse score range. This command is part of the experimental vector sorted set type. See [Vector Sorted Sets](../topics/zvset.md) for ordering and vector-score syntax.

This command is a compatibility form of `ZVRANGE key max min BYSCORE REV`. The first bound is the upper bound and the second is the lower bound.

## Reply

Array: members in reverse vector order, optionally with score vectors.

## Examples

```
127.0.0.1:6379> ZVADD vectors 1#2 a 1#3 b 2#1 c
(integer) 3
127.0.0.1:6379> ZVREVRANGEBYSCORE vectors 1#3 1#2
1) "b"
2) "a"
```
