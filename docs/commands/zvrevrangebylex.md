Returns members in a reverse lexicographical range. This command is part of the experimental vector sorted set type. See [Vector Sorted Sets](../topics/zvset.md) for ordering and vector-score syntax.

This command is a compatibility form of `ZVRANGE key max min BYLEX REV`. It requires every member in the key to share the same score vector.

## Reply

Array: members in reverse lexicographical order.

## Examples

```
127.0.0.1:6379> ZVADD vectors 1#2 a 1#2 b 1#2 c
(integer) 3
127.0.0.1:6379> ZVREVRANGEBYLEX vectors (c [a
1) "b"
2) "a"
```
