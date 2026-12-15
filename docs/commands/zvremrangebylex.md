Removes members in a lexicographical range. This command is part of the experimental vector sorted set type. See [Vector Sorted Sets](../topics/zvset.md) for ordering and vector-score syntax.

Like other lexicographical operations, this command requires every member in the key to share the same score vector. Bounds use `[member`, `(member`, `-`, and `+`.

## Reply

Integer: the number of members removed.

## Examples

```
127.0.0.1:6379> ZVADD vectors 1#2 a 1#2 b 1#2 c
(integer) 3
127.0.0.1:6379> ZVREMRANGEBYLEX vectors [a (c
(integer) 2
```
