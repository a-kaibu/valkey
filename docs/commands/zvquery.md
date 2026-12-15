Scans a vector sorted set while applying per-dimension range filters. This command is part of the experimental vector sorted set type. See [Vector Sorted Sets](../topics/zvset.md) for ordering and vector-score syntax.

Every `FILTER dimension min max` clause is a scalar inclusive or exclusive range over one vector dimension. Prefix a scalar bound with `(` to make it exclusive. Use `-` as an unbounded lower bound and `+` as an unbounded upper bound. All filters must match.

Filters on dimension zero use the vector ordering to restrict the scan. Filters on later dimensions are evaluated while scanning. `LIMIT offset count` skips matching elements before returning up to `count` elements; a negative count means unlimited.

This command is experimental and is intended as a proof of concept rather than a complete secondary-index API.

## Reply

Array: matching members in vector order, optionally with score vectors when `WITHSCORES` is used.

## Examples

```
127.0.0.1:6379> ZVADD players 1000#20#5 alice 1100#25#7 bob 1200#30#6 carol
(integer) 3
127.0.0.1:6379> ZVQUERY players FILTER 0 1000 1200 FILTER 1 20 25
1) "alice"
2) "bob"
127.0.0.1:6379> ZVQUERY players FILTER 0 (1000 + LIMIT 0 1 WITHSCORES
1) "bob"
2) "1100#25#7"
```
