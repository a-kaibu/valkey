Pops one or more members from the first non-empty vector sorted set among the supplied keys. This command is part of the experimental vector sorted set type. See [Vector Sorted Sets](../topics/zvset.md) for ordering and vector-score syntax.

`MIN` pops from the low end of the vector ordering and `MAX` from the high end. The optional `COUNT` defaults to 1.

## Reply

One of the following:

* Null array: when all keys are missing or empty.
* Array: the key name followed by the popped member/score-vector pairs.

## Examples

```
127.0.0.1:6379> ZVADD vectors 1#2 a 2#3 b
(integer) 2
127.0.0.1:6379> ZVMPOP 1 vectors MIN COUNT 1
1) "vectors"
2) 1) 1) "a"
      2) "1#2"
```
