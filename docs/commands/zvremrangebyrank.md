Removes members in a rank range. This command is part of the experimental vector sorted set type. See [Vector Sorted Sets](../topics/zvset.md) for ordering and vector-score syntax.

`start` and `stop` are zero-based inclusive ranks; negative indexes count from the end of the key.

## Reply

Integer: the number of members removed.

## Examples

```
127.0.0.1:6379> ZVADD vectors 1#2 a 2#3 b 3#4 c
(integer) 3
127.0.0.1:6379> ZVREMRANGEBYRANK vectors 0 1
(integer) 2
```
