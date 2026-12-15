Removes and returns up to `count` members with the highest score vectors. This command is part of the experimental vector sorted set type. See [Vector Sorted Sets](../topics/zvset.md) for ordering and vector-score syntax.

When omitted, `count` is 1. A count larger than the cardinality does not produce an error.

## Reply

Array: popped members and their score vectors.

## Examples

```
127.0.0.1:6379> ZVADD vectors 1#2 a 2#3 b
(integer) 2
127.0.0.1:6379> ZVPOPMAX vectors
1) "b"
2) "2#3"
```
