Returns the number of members with score vectors in the range from `min` to `max`. This command is part of the experimental vector sorted set type. See [Vector Sorted Sets](../topics/zvset.md) for ordering and vector-score syntax.

Bounds use vector notation. Prefix a bound with `(` to make it exclusive. Scalar `-inf` and `+inf` are expanded to every dimension. A bare `-` or `+` means unbounded below or above respectively.

## Reply

Integer: the number of members in the range.

## Examples

```
127.0.0.1:6379> ZVADD vectors 1#2 alpha 1#3 beta 2#1 gamma
(integer) 3
127.0.0.1:6379> ZVCOUNT vectors 1#2 1#3
(integer) 2
127.0.0.1:6379> ZVCOUNT vectors (1#2 +inf
(integer) 2
```
