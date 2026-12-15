Increments every component of a member's score vector by the corresponding component of `increment`. This command is part of the experimental vector sorted set type. See [Vector Sorted Sets](../topics/zvset.md) for ordering and vector-score syntax.

If the member does not exist, it is created with a zero vector before applying the increment. If the key does not exist, a new vector sorted set is created. All vectors in one key must have the same dimensions.

## Reply

Bulk string: the new score vector of the member. If an arithmetic result is `NaN`, the command returns an error and does not modify the key.

## Examples

```
127.0.0.1:6379> ZVADD vectors 1#2 alpha
(integer) 1
127.0.0.1:6379> ZVINCRBY vectors 0.5#-1 alpha
"1.5#1"
```
