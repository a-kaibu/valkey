Returns the rank that a score vector would occupy if it were inserted into the key. This command is part of the experimental vector sorted set type. See [Vector Sorted Sets](../topics/zvset.md) for ordering and vector-score syntax.

The score does not need to belong to an existing member. Members with equal score vectors are ordered by member name after the score vector; this command reports the insertion position before equal-score members in the forward direction. Use `ZVREVRANKBYSCORE` for the reverse direction.

## Reply

Integer: the insertion rank, or zero when the key does not exist.

## Examples

```
127.0.0.1:6379> ZVADD vectors 1#2 a 1#3 b 2#1 c
(integer) 3
127.0.0.1:6379> ZVRANKBYSCORE vectors 1#3
(integer) 1
```
