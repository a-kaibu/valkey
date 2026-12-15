Returns random members from a vector sorted set. This command is part of the experimental vector sorted set type. See [Vector Sorted Sets](../topics/zvset.md) for ordering and vector-score syntax.

With no count, one random member or null is returned. A positive count returns distinct members. A negative count allows repetitions and its absolute value is the number of returned elements. `WITHSCORES` includes score vectors.

## Reply

One of the following:

* Bulk string: one member when no count is supplied.
* Array: random members when a count is supplied.

## Examples

```
127.0.0.1:6379> ZVADD vectors 1#2 a 2#3 b
(integer) 2
127.0.0.1:6379> ZVRANDMEMBER vectors
"a"
```
