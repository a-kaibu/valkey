Returns the cardinality of the intersection of vector sorted sets. This command is part of the experimental vector sorted set type. See [Vector Sorted Sets](../topics/zvset.md) for ordering and vector-score syntax.

Keys that do not exist are treated as empty sets. When `LIMIT` is positive, the computation stops after `limit` matching members have been counted.

## Reply

Integer: the number of members in the resulting intersection, capped by `LIMIT` when supplied.

## Examples

```
127.0.0.1:6379> ZVADD v1 1#2 a 2#3 b
(integer) 2
127.0.0.1:6379> ZVADD v2 3#4 a 4#5 c
(integer) 2
127.0.0.1:6379> ZVINTERCARD 2 v1 v2
(integer) 1
```
