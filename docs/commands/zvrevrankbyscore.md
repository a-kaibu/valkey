Returns the reverse rank that a score vector would occupy if it were inserted into the key. This command is part of the experimental vector sorted set type. See [Vector Sorted Sets](../topics/zvset.md) for ordering and vector-score syntax.

The score does not need to belong to an existing member. Reverse ranks count members with strictly greater vectors.

## Reply

Integer: the reverse insertion rank, or zero when the key does not exist.

## Examples

```
127.0.0.1:6379> ZVADD vectors 1#2 a 1#3 b 2#1 c
(integer) 3
127.0.0.1:6379> ZVREVRANKBYSCORE vectors 1#3
(integer) 1
```
