Blocking form of `ZVMPOP`. This command is part of the experimental vector sorted set type. See [Vector Sorted Sets](../topics/zvset.md) for ordering and vector-score syntax.

When all supplied vector sorted sets are missing or empty, the client blocks up to `timeout` seconds. A timeout of zero blocks indefinitely. When data becomes available, the first non-empty key in argument order is popped.

## Reply

One of the following:

* Null array: when the timeout expires.
* Array: the key name followed by popped member/score-vector pairs.

## Examples

```
127.0.0.1:6379> ZVADD vectors 1#2 a
(integer) 1
127.0.0.1:6379> BZVMPOP 0 1 vectors MIN COUNT 1
1) "vectors"
2) 1) 1) "a"
      2) "1#2"
```
