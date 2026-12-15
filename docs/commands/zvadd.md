Adds one or more members to a vector sorted set, or updates the score vector of members that already exist. This command is part of the experimental vector sorted set type. See [Vector Sorted Sets](../topics/zvset.md) for ordering and vector-score syntax.

Every score is a vector of components separated by `#`, such as `1#2.5#7`. The first member inserted into a key determines its number of dimensions. All later score vectors for the key must have the same number of dimensions.

`ZVADD` returns the number of members added, not including members whose score was updated.

The options are:

* `NX`: only add new members; do not update existing members.
* `XX`: only update existing members; do not add new members.
* `GT`: only update an existing member when the new vector is lexicographically greater than the current vector.
* `LT`: only update an existing member when the new vector is lexicographically smaller than the current vector.
* `CH`: return the number of members added or updated.
* `INCR`: increment the member's vector component-wise instead of replacing it. Only one score/member pair is accepted in this mode.

`NX` and `XX` cannot be combined. `GT` and `LT` cannot be combined, and neither can be combined with `NX`.

## Reply

One of the following:

* Integer: the number of members added, or the number added or updated when `CH` is used.
* Bulk string: the resulting vector when `INCR` is used.
* Null: when `INCR` is used and the operation is skipped because of `NX` or `XX`.

## Examples

```
127.0.0.1:6379> ZVADD vectors 1#2 alpha 1#3 beta 2#1 gamma
(integer) 3
127.0.0.1:6379> ZVADD vectors CH 4#0 alpha
(integer) 1
127.0.0.1:6379> ZVSCORE vectors alpha
"4#0"
127.0.0.1:6379> ZVADD vectors INCR 1#-2 alpha
"5#-2"
```
