Counts members in a lexicographical range. This command is part of the experimental vector sorted set type. See [Vector Sorted Sets](../topics/zvset.md) for ordering and vector-score syntax.

This command is available only when every member in the key has the same score vector, because member lexicographical order is the ordering tie-breaker. Bounds use the sorted-set lexicographical syntax: `[member`, `(member`, `-`, and `+`.

## Reply

Integer: the number of members in the lexicographical range.

## Examples

```
127.0.0.1:6379> ZVADD vectors 1#2 a 1#2 b 1#2 c
(integer) 3
127.0.0.1:6379> ZVLEXCOUNT vectors - +
(integer) 3
127.0.0.1:6379> ZVLEXCOUNT vectors [a (c
(integer) 2
```
