Returns the number of members in the vector sorted set stored at `key`. This command is part of the experimental vector sorted set type. See [Vector Sorted Sets](../topics/zvset.md) for ordering and vector-score syntax.

## Reply

Integer: the cardinality of the vector sorted set, or zero when the key does not exist.

## Examples

```
127.0.0.1:6379> ZVADD vectors 1#2 alpha 1#3 beta
(integer) 2
127.0.0.1:6379> ZVCARD vectors
(integer) 2
```
