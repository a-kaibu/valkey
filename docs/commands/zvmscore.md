Returns the score vectors of multiple members in one call. This command is part of the experimental vector sorted set type. See [Vector Sorted Sets](../topics/zvset.md) for ordering and vector-score syntax.

Missing members produce null elements. The order of reply elements follows the order of the member arguments.

## Reply

Array: one score vector or null for every requested member.

## Examples

```
127.0.0.1:6379> ZVADD vectors 1#2 a 2#3 b
(integer) 2
127.0.0.1:6379> ZVMSCORE vectors a b missing
1) "1#2"
2) "2#3"
3) (nil)
```
