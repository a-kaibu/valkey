Incrementally scans members of a vector sorted set. This command is part of the experimental vector sorted set type. See [Vector Sorted Sets](../topics/zvset.md) for ordering and vector-score syntax.

The command follows the same cursor, `MATCH`, and `COUNT` model as `ZSCAN`. Small compact-encoded keys are returned in one scan step; large keys use the underlying hashtable cursor. The order of returned elements is not guaranteed.

## Reply

Array: a cursor followed by member/score-vector pairs. A cursor of zero ends the iteration.

## Examples

```
127.0.0.1:6379> ZVADD vectors 1#2 a 2#3 b
(integer) 2
127.0.0.1:6379> ZVSCAN vectors 0
1) "0"
2) 1) "a"
   2) "1#2"
   3) "b"
   4) "2#3"
```
