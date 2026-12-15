Removes members from a vector sorted set. This command is part of the experimental vector sorted set type. See [Vector Sorted Sets](../topics/zvset.md) for ordering and vector-score syntax.

Members that do not exist are ignored. When the last member is removed, the key itself is deleted.

## Reply

Integer: the number of members removed.

## Examples

```
127.0.0.1:6379> ZVADD vectors 1#2 a 2#3 b
(integer) 2
127.0.0.1:6379> ZVREM vectors a missing
(integer) 1
```
