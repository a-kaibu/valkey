Returns the rank of a member in vector order, ordered from low to high. This command is part of the experimental vector sorted set type. See [Vector Sorted Sets](../topics/zvset.md) for ordering and vector-score syntax.

Ranks are zero-based. `WITHSCORE` also returns the member's vector score. Use `ZVREVRANK` for high-to-low ordering.

## Reply

One of the following:

* Null: when the key or member does not exist.
* Integer: the rank when `WITHSCORE` is not used.
* Array: rank and score vector when `WITHSCORE` is used.

## Examples

```
127.0.0.1:6379> ZVADD vectors 1#2 a 2#3 b
(integer) 2
127.0.0.1:6379> ZVRANK vectors b
(integer) 1
127.0.0.1:6379> ZVRANK vectors b WITHSCORE
1) (integer) 1
2) "2#3"
```
