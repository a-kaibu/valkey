Computes the intersection of vector sorted sets and returns the members in the result. This command is part of the experimental vector sorted set type. See [Vector Sorted Sets](../topics/zvset.md) for ordering and vector-score syntax.

Keys that do not exist are treated as empty sets. All non-empty input keys must have the same number of dimensions. Scores from inputs are combined with `WEIGHTS` and `AGGREGATE` using the same option model as sorted sets. `SUM` is component-wise; `MIN` and `MAX` select whole vectors lexicographically.

## Reply

Array: the members in the intersection, optionally with score vectors when `WITHSCORES` is used.

## Examples

```
127.0.0.1:6379> ZVADD v1 1#2 a 2#3 b
(integer) 2
127.0.0.1:6379> ZVADD v2 3#4 a 4#5 c
(integer) 2
127.0.0.1:6379> ZVINTER 2 v1 v2 WITHSCORES
1) "a"
2) "4#6"
```
