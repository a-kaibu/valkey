Returns the score vector of one member. This command is part of the experimental vector sorted set type. See [Vector Sorted Sets](../topics/zvset.md) for ordering and vector-score syntax.

## Reply

One of the following:

* Bulk string: the member's vector score.
* Null: when the key or member does not exist.

## Examples

```
127.0.0.1:6379> ZVADD vectors 1#2 a
(integer) 1
127.0.0.1:6379> ZVSCORE vectors a
"1#2"
```
