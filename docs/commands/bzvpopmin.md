Blocking form of `ZVPOPMIN`. This command is part of the experimental vector sorted set type. See [Vector Sorted Sets](../topics/zvset.md) for ordering and vector-score syntax.

When the key is missing or empty, the client blocks up to `timeout` seconds. A timeout of zero blocks indefinitely.

## Reply

Array: the key, popped member, and score vector, or null when the timeout expires.

## Examples

```
127.0.0.1:6379> ZVADD vectors 1#2 a
(integer) 1
127.0.0.1:6379> BZVPOPMIN vectors 0
1) "vectors"
2) "a"
3) "1#2"
```
