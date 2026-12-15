# ZVSET PoC design and validation notes

ZVSET (Vector Sorted Set) is an experimental native multi-score sorted set.
Each member has a vector of `double` scores. Vectors are compared
lexicographically from the first dimension to the last, with the member name as
the final tie breaker.

This document describes the current branch. Older measurement notes in the
commit history were useful while developing the PoC, but are not evidence for
the current commits.

<!-- SPDX-License-Identifier: BSD-3-Clause -->

## Command surface

The branch implements 38 command names.

Basic operations:

- `ZVADD` (`NX`, `XX`, `GT`, `LT`, `CH`, `INCR`), `ZVREM`, `ZVSCORE`,
  `ZVMSCORE`, `ZVCARD`, `ZVINCRBY`
- `ZVRANK` / `ZVREVRANK` with optional `WITHSCORE`
- `ZVRANKBYSCORE` / `ZVREVRANKBYSCORE`

Ranges:

- `ZVRANGE` with rank, `BYSCORE`, `BYLEX`, `REV`, `LIMIT`, and `WITHSCORES`
- compatibility wrappers `ZVREVRANGE`, `ZVRANGEBYSCORE`,
  `ZVREVRANGEBYSCORE`, `ZVRANGEBYLEX`, `ZVREVRANGEBYLEX`
- `ZVCOUNT`, `ZVLEXCOUNT`, `ZVRANGESTORE`
- `ZVREMRANGEBYRANK`, `ZVREMRANGEBYSCORE`, `ZVREMRANGEBYLEX`

Pop operations:

- `ZVPOPMIN`, `ZVPOPMAX`, `ZVMPOP`
- `BZVPOPMIN`, `BZVPOPMAX`, `BZVMPOP`

Set operations:

- `ZVUNION`, `ZVUNIONSTORE`, `ZVINTER`, `ZVINTERSTORE`, `ZVDIFF`,
  `ZVDIFFSTORE`, `ZVINTERCARD`
- `SUM` aggregates vector components. `MIN` and `MAX` compare whole vectors.
  NaN components produced by infinite arithmetic are normalized to zero.

Other operations:

- `ZVRANDMEMBER`, `ZVSCAN`
- experimental `ZVQUERY` (`FILTER dim min max` conjunction, optional `LIMIT`
  and `WITHSCORES`)

The compatibility range wrappers are thin wrappers over the shared range core.
They make the API broad, but they are also part of the API-surface cost of this
PoC.

## Representation and ordering

Existing scalar ZSET and `OrderedIndex` are not changed. ZVSET uses `fbtree`
directly. Each element is one packed SDS item:

```text
+------+----------+----------+-----+----------+--------+
| dims | score[0] | score[1] | ... | score[n] | member |
+------+----------+----------+-----+----------+--------+
   1B       8B         8B              8B      variable
```

Each score is converted to the same sortable big-endian `uint64_t`
representation used by `ordered_index.c`. Both implementations now use the
shared `sortableScoreEncode()` / `sortableScoreDecode()` helpers in
`src/sortable_score.h`. Reusing `OrderedIndex` itself is still not
straightforward because it hides a single-score packed-key representation,
while a ZVSET key has a dimension-dependent multi-score prefix.

The tree compares packed keys bytewise. Since every item in one key has the
same dimension count, the leading dimension byte does not affect ordering.
Ordering is therefore:

1. `score[0]`
2. `score[1]`, and so on
3. binary lexicographic member order when all scores are equal

Score syntax in the command protocol is `1#2#3.5`. Parsing and validation are
isolated in `zvScoreParse()`. `NaN` is rejected, negative zero is canonicalized
to positive zero, and dimensions must be in the range 1..255. Scalar `-inf` and
`+inf` range bounds expand to vectors whose dimensions are all that infinity,
matching the useful TairZset-compatible behavior.

## Compact and btree representations

The `zvset` structure tracks two internal representations:

- compact: a sorted array of packed-item SDS pointers plus one 16-bit hash tag
  per member. There is no hashtable or fbtree. Score-ordered insertion and
  range seeks use binary search over packed items, but member lookup scans the
  tag array linearly and dereferences only tag matches. `ZVRANK` therefore has
  linear member-lookup/rank cost in this representation even though ordered
  range access itself is array-indexed.
- btree: fbtree plus a member hashtable, like the scalar ZSET architecture.

A scalar-ZSET-style listpack is not a drop-in replacement for this compact
form. The rest of the ZVSET implementation passes stable SDS item handles
through the btree, hashtable, iterators, and set-operation builders. A
listpack copies entry bytes and does not expose stable SDS handles; every
access would either need a temporary SDS allocation/copy or a wider rewrite
of the item abstraction to explicit pointer-plus-length values. That wider
rewrite may still be the right upstream design, but it is not a simple reuse
of the existing listpack encoding. The current compact array is therefore a
compromise: it avoids btree and hashtable overhead for small keys while
retaining the same packed-item ownership model as the btree encoding.

The thresholds intentionally reuse `zset-max-listpack-entries` and
`zset-max-listpack-value` for the PoC. The value threshold is applied to the
member length only; it does not include the 8-bytes-per-dimension score
prefix, so high-dimensional compact entries can be much larger than a scalar
ZSET user would expect from the same setting. Compact representation has a
hard cap of 4096 entries and converts to btree on growth. There is no
conversion back. Store commands and RDB load choose the initial representation
from the result size.

An important design caveat is that the object encoding is always
`OBJ_ENCODING_BTREE`; `OBJECT ENCODING` is special-cased to report `compact`
or `btree` from the zvset internals. This avoids stale encoding metadata while
the representation is owned by `zvset`, but it weakens the normal meaning of
the object encoding field. A production design should either make conversion
part of the object layer or use a real packed representation.

## Persistence, replication, and integration points

The branch wires ZVSET through the normal object lifecycle:

- object free, dup, memory sizing, dismiss, lazyfree, defrag, digest
- RDB save/load and AOF rewrite
- `DUMP` / `RESTORE`, replication, full sync, command propagation
- `COPY`, `SCAN`, `TYPE`, `OBJECT ENCODING`, keyspace notifications
- blocking operations through a separate `BLOCKED_ZVSET` state
- cluster type handling for blocking commands
- memory prefetch for pipelined member lookups in btree encoding

Keyspace notifications currently use the existing sorted-set notification
class (`z`) because the API is a sorted-set-family API. Whether a separate
ZVSET notification class is preferable is an upstream API decision; adding one
would consume another notification bit and require documentation.

`RDB_TYPE_ZVSET` is 24 and the PoC uses `RDB_VERSION` 82. This follows the
existing pattern used when type 23 was added with RDB 81: an older server must
not treat a file containing the new type as a same-version compatible file.
`rdbGetObjectType()` also refuses to emit the type for an RDB 81-or-older
replication target, and the cross-version replication test covers that failure
mode when an older server binary is available. The type number, version, and
release mapping are still experimental and need upstream allocation before any
real release.

The module API reports ZVSET as `VALKEYMODULE_KEYTYPE_ZVSET` and
`ValkeyModule_ValueLength()` returns its cardinality. There are no
ZVSET-specific low-level module APIs in this PoC; modules can use
`ValkeyModule_Call()` for ZV commands.

## Correctness validation performed on this branch

The local environment is MSYS2 on Windows with the `select` multiplexer. It is
useful for correctness validation, but it is not evidence for Linux `epoll`,
production io-threads behavior, production latency, ASan, or valgrind. MSYS
`usleep()` sleeps for about 15 ms even when asked for 1 us-10 ms, which makes
several upstream timing-sensitive replication tests impossible to interpret on
this platform.

Validated on the current branch/build:

- full MSYS2 build: passed
- `RdbTest.ZvsetObjectTypeRequiresRdb82` and
  `RdbTest.ReplicaRdbVersionUsesReleaseCompatibility`: 2/2 passed
- full GoogleTest binary, run through `gtest_parallel`: 1020/1052 passed.
  The 32 failures are confined to `SocketPrioritizationTest` and
  `ClusterIOOffloadTest` cases that fail identically on the clean upstream
  MSYS baseline because TCP connection types and QoS event loops are
  unavailable in this environment. Directly running many suites in one process
  can hit the existing duplicate-subcommand assertion because multiple
  fixtures call `populateCommandTable()`; the upstream unit harness expects
  per-test process isolation through `gtest_parallel`, so that direct-run
  artifact is not ZVSET evidence.
- `unit/type/zvset`, `integration/zvset-durability`, and
  `integration/valkey-check-rdb` in one post-RDB-change run: 198 passed,
  0 failed
- `unit/moduleapi/zset`: 17 passed, 0 failed
- `unit/io-threads`: 5 passed, 0 failed after fixing the test harness'
  paused-process detection on Cygwin/MSYS
- `unit/reply-blocking` in isolation: 136 passed, 0 failed; failures seen in
  highly parallel MSYS runs did not reproduce in the isolated run
- actual cross-version replication with a Valkey 9.1.5 binary: 11 passed,
  0 failed, including the check that a pre-ZVSET replica cannot sync a ZVSET
  but does not prevent a current replica from syncing
- cross-version replication against another current binary: 9 passed,
  0 failed, including successful ZVSET full sync

Earlier validation on substantially the same ZV implementation:

- `unit/type/zset`: 389 passed, 0 failed under the UBSan-trap build
- the ZV/durability tests under the UBSan-trap build: passed
- ASan is unsupported by this MSYS target, so no ASan claim is made here

### Integration-suite coverage

All 45 files under `tests/integration/` have now been executed at least once
in serial MSYS runs against this branch. 38 files completed without errors:
`aof`, `aof-integrity`, `block-repl`, `convert-ziplist-hash-on-load`,
`convert-ziplist-zset-on-load`, `convert-zipmap-hash-on-load`, `corrupt-dump`,
`corrupt-dump-fuzzer`, `cross-version-replication`, `dismiss-mem`, `failover`,
`full-sync-time`, `logging`, `psync2`, `psync2-master-restart`,
`psync2-pingoff`, `rdb`, `rdb-compression`, `rdb-slot-import`,
`repl-fullsync-compression`, `replica-redirect`, `replication-2`,
`replication-3`, `replication-4`, `replication-aof-sync`, `replication-buffer`,
`replication-busy-psync`, `replication-durability-cap`,
`replication-flow-control`, `replication-multi-cmd`, `replication-psync`,
`scan-family-consistency`, `shutdown`, `skip-rdb-checksum`, `throttle-repl`,
`valkey-benchmark`, `valkey-check-rdb`, and `zvset-durability`.

Seven files did not complete cleanly. None of these failures involves a ZVSET
payload, but they still need Linux/baseline evidence before the branch can be
called fully validated:

| file | branch result | current classification |
|---|---|---|
| `aof-multi-part` | 41 passed, 5 failed | same 5 symlink/ELOOP/EACCES failures on clean upstream MSYS baseline |
| `aof-race` | startup assertion before tests | same startup assertion on clean upstream MSYS baseline |
| `dual-channel-replication` | 43 passed, 10 failed | exactly the same 43/10 pass/fail counts and same 10 test names on clean upstream MSYS with only the paused-process test-harness fix applied |
| `psync2-reg` | 26 passed, 1 failed | same MSYS `kill`/already-exited-process failure on clean upstream baseline |
| `repl-compression` | 18 passed, 4 failed | the same 4 renegotiation/dual-channel failures reproduce on clean upstream MSYS; several are inflated by the 15 ms `usleep()` granularity |
| `replication` | 152 passed, 5 failed, runner terminated during later tests | FUNCTION-full-sync failures are explained by `rdb-key-save-delay` taking about 15 ms per key on MSYS; the extracted cached-primary test fails identically on clean upstream MSYS (`master_link_status: down`), and the one EINTR failure remains a platform-specific connection artifact rather than ZVSET evidence |
| `valkey-cli` | 49 passed, then harness hang in the selected-DB reconnect test | clean upstream MSYS shows the same harness failure/hang |

The file-by-file serial run also passed all ZVSET-adjacent persistence files
(`rdb`, compression variants, `valkey-check-rdb`, and `zvset-durability`) and
all `replication-psync` tests (90 passed, 0 failed). The remaining failures are
therefore not evidence of a ZVSET correctness regression, but they are also not
a substitute for a clean Linux integration run.

## Performance evidence and uncertainty

Benchmarks in this environment are loopback MSYS/select measurements. They are
sensitive to noise and must not be presented as production numbers.

### Incremental `ZVMSCORE`, reply, and prefetch experiments

The strongest local evidence uses paired servers, deterministic data, alternating
measurement order, and server-side `INFO commandstats` times. Ratios below are
A/B **time ratios**, so a value above 1 means A was slower (B was faster).
An A/A control using the same current binary on both sides had median ratios of
0.996x-1.005x, while individual pairs still varied by roughly 10%-25%. Small
single-digit differences should therefore not be overinterpreted.

With prefetch disabled on both sides, the original PoC binary (A) was compared
with the current head (B), using N=300000, dimensions=16, random pipelined
lookups, and 20 paired repetitions:

| case | original us | current us | original/current time ratio |
|---|---:|---:|---:|
| `ZVMSCORE` 10 members | 17.165 | 14.735 | 1.105x |
| `ZVMSCORE` 64 members | 110.200 | 96.487 | 1.103x |
| `ZVRANGE` 100 WITHSCORES | 128.405 | 132.555 | 0.969x |
| `ZVRANGEBYSCORE` 100 WITHSCORES | 136.780 | 132.975 | 1.041x |
| pipelined `ZVSCORE` | 1.872 | 2.043 | 0.949x |

A same-current-binary comparison with prefetch disabled (A) versus enabled (B)
was essentially neutral and, if anything, slightly favored disabling prefetch
in this single-client loopback pipeline:

| case | prefetch off us | prefetch on us | off/on time ratio |
|---|---:|---:|---:|
| `ZVMSCORE` 10 members | 14.305 | 14.500 | 0.996x |
| `ZVMSCORE` 64 members | 91.050 | 90.750 | 0.994x |
| pipelined `ZVSCORE` | 1.655 | 1.740 | 0.982x |

The defensible conclusion is therefore narrow: the `ZVMSCORE` improvement is
primarily attributable to batch hashtable lookup, not nested prefetch. Nested
prefetch is activated in this build, but no latency benefit is proven by this
microbenchmark. Range measurements changed direction across label reversals,
so the reply-helper refactor should be treated as performance-neutral within
MSYS noise, not as either a proven win or a proven regression.

### Set-operation causality and a scalar-ZSET falsification experiment

ZVSET store operations currently accumulate in a hashtable, sort the result,
and insert it in ascending order. The radix sort is real but not the main
architectural story. In a forced-qsort experiment at N=100000, dimensions=1,
the radix build was faster for several large operations but often only
modestly:

| case | radix us | forced qsort us | radix/qsort time ratio |
|---|---:|---:|---:|
| `ZVINTERSTORE` | 106167 | 115086 | 0.881x |
| `ZVUNIONSTORE AGGREGATE MIN` | 77702 | 81424 | 0.899x |
| `ZVUNIONSTORE AGGREGATE SUM` | 78833 | 96717 | 0.793x |
| `ZVDIFFSTORE` | 8408 | 8387 | 0.961x |
| `ZVINTERCARD` | 38467 | 34298 | 1.011x |

The radix implementation keeps two 16-byte sort entries per result member in
addition to the item-pointer array, so this modest CPU win costs roughly 32
bytes per result member of extra transient memory (about 40 bytes including
the pointer array). That is a questionable tradeoff and needs either a
memory-lighter sort design or stronger Linux evidence.

More importantly, a throwaway upstream-scalar-ZSET experiment showed that much
of the apparent ZV set-operation advantage is **not inherent to ZVSET**. The
experimental scalar patch did three things only inside `t_zset.c`:

1. iterated btree inputs through their hashtable rather than walking the
   ordered index when order was not needed;
2. used a packed btree input item directly as the hashtable lookup key instead
   of copying every member to a temporary SDS;
3. sorted detached union result items before inserting them into the result
   ordered index.

On the same paired half-overlapping scalar workload (N=30000), full result
replies and weighted aggregate results matched upstream. Timings were:

| scalar ZSET case | upstream us | experiment us | upstream/experiment time ratio |
|---|---:|---:|---:|
| `ZUNIONSTORE` | 35023 | 21307 | 1.778x |
| `ZINTERSTORE` | 15002 | 11596 | 1.297x |
| `ZINTERCARD` | 13240 | 1402 | 9.272x |
| `ZDIFFSTORE` | 14366 | 15099 | 0.953x |
| `ZRANGESTORE` | 187 | 205 | 0.947x |

This is a critical falsification result: most of the large set-operation win
previously attributed to ZVSET can be reproduced by removing avoidable scalar
ZSET copying and unordered tree insertion. It substantially weakens the
performance argument for adding a new native type, while also suggesting a
useful upstream follow-up.

The first experiment was not upstream-ready. Static review found a real bug in
its non-btree-input fallback path: `zuiFind()` could pass a NULL `val->ele` to
`zsetMarkLookupKey()` instead of first materializing the value with
`zuiSdsFromValue()`. A follow-up deterministic-friendly variant was therefore
tested. That variant:

- kept the existing reverse `OrderedIndex` input iteration instead of scanning
  input hashtables;
- still carried the packed input item and used it directly for btree hashtable
  lookups;
- avoided temporary SDS copies when creating accumulated result items;
- sorted detached union results before ordered-index insertion;
- fixed the NULL lookup-key fallback bug.

This variant passed the complete `unit/type/zset` suite on MSYS (389 passed,
0 failed). On the same paired workload with 10 repetitions, it retained most of
the improvement:

| scalar ZSET case | upstream us | ordered-input experiment us | upstream/experiment time ratio |
|---|---:|---:|---:|
| `ZUNIONSTORE` | 34204 | 21320 | 1.606x |
| `ZINTERSTORE` | 14634 | 11450 | 1.313x |
| `ZINTERCARD` | 13017 | 1812 | 7.000x |
| `ZDIFFSTORE` | 13850 | 11811 | 1.177x |
| `ZRANGESTORE` | 193 | 192 | 0.995x |

Thus the unordered hashtable input scan is not required for most of the win.
The largest `ZINTERCARD` gain comes primarily from avoiding temporary SDS
lookup keys; union/interstore gains come from copy avoidance plus sorted bulk
insertion. `ZRANGESTORE` is included as an untouched control and is neutral.

One initially suspected determinism problem does **not** by itself invalidate
even the unordered-scan version: because each member occurs at most once in
each input, the outer input-key order rather than the iteration order within
one input determines the order of `AGGREGATE SUM` contributions. Nevertheless,
the ordered-input variant is the safer and more conservative design. It remains
an experiment outside this branch: before upstream review it needs Linux
benchmarks, memory measurements, integration/replication validation, and a
careful review of its dependency on the packed `OrderedIndexItem` representation
remaining compatible with the zset hashtable callbacks.

### Scalar ZSET regression check

A broad scalar-ZSET A/B run against the upstream baseline produced a geometric
mean of about 0.990x for time (slightly slower but within the noise of this
setup), with essentially unchanged memory in the paired datasets. This does not
prove the absence of regressions on Linux; it only found no large scalar-ZSET
regression in the local environment.

### ZV dimension 1 versus scalar ZSET

A same-branch comparison gave a geometric mean around 1.481x for ZVSET, but
the distribution matters more than the mean:

- large wins are concentrated in set operations and some range/random-read
  workloads
- several btree point/update operations were slower in the same run
  (`add-update` about 0.73x, `incrby` about 0.78x, `count` about 0.70x)

Given the scalar falsification experiment above, the geometric mean must not
be interpreted as an inherent ZVSET advantage. Point operations still pay for
wider packed keys and additional logic, while bulk-operation advantages are
partly reproducible in scalar ZSET with better use of existing structures.
Linux/epoll profiling is still needed before treating any of these performance
results as production evidence.

## Memory measurements

`MEMORY USAGE key SAMPLES 0`, same generated members and scores.

### ZVSET versus scalar ZSET

| dataset | ZSET bytes | ZVSET bytes | ratio |
|---|---:|---:|---:|
| small, d1, 64 members | 1127 | 1956 | 1.736x |
| small, d4, 64 members | 1127 | 3620 | 3.212x |
| small, d16, 64 members | 1127 | 9765 | 8.665x |
| large, d1, 3000 members | 132184 | 135220 | 1.023x |
| large, d4, 3000 members | 132184 | 213220 | 1.613x |
| large, d16, 3000 members | 132184 | 501221 | 3.792x |

The dimension scaling is close to the expected 8 bytes per additional score
component per member. With the benchmark's 8-byte member names, the packed
payload is 17 bytes per member at dimension 1, 41 at dimension 4, and 137 at
dimension 16. Most of the dimension scaling is therefore the cost of the
additional doubles, not index overhead. At dimension 1 the large btree ZVSET
uses only about one byte per member more than the scalar btree ZSET in this
dataset, which is consistent with the added dimension byte. The small-key
regression is structural: compact ZVSET still stores one SDS allocation per
item plus pointer/tag arrays, while scalar listpack ZSET stores entries
inline. In the measured 64-member datasets, after subtracting the expected
score-payload growth, the remaining representation overhead is roughly 0.8-1.0
KiB per key across dimensions; total memory still grows rapidly with the
dimension count because the score payload itself grows.

Set-operation construction has a separate transient cost. The radix-sort
builder keeps two 16-byte sort entries per result member in addition to the
item-pointer array and the accumulating hashtable/items, so a large STORE
operation can use roughly 40 bytes per result member of temporary memory
while ordering the result. That cost is not visible in the steady-state
`MEMORY USAGE` numbers above.

### Compact versus forced btree ZVSET

Steady-state memory scaling for identical generated datasets:

| members | dims | compact bytes | btree bytes | compact/btree |
|---:|---:|---:|---:|---:|
| 64 | 1 | 1951 | 5511 | 0.354x |
| 256 | 1 | 7519 | 14407 | 0.522x |
| 1024 | 1 | 29791 | 51143 | 0.583x |
| 4096 | 1 | 118879 | 199431 | 0.596x |
| 64 | 4 | 3615 | 7175 | 0.504x |
| 256 | 4 | 14175 | 21063 | 0.673x |
| 1024 | 4 | 56415 | 77767 | 0.725x |
| 4096 | 4 | 225375 | 305927 | 0.737x |
| 64 | 16 | 9759 | 13319 | 0.733x |
| 256 | 16 | 38751 | 45639 | 0.849x |
| 1024 | 16 | 154719 | 176071 | 0.879x |
| 4096 | 16 | 618591 | 699143 | 0.885x |

The CPU cost of the linear compact tag scan is equally important. Server-side
times for dimension 1 were:

| members | case | compact us | btree us | compact/btree time |
|---:|---|---:|---:|---:|
| 64 | `ZVSCORE` existing middle member | 0.260 | 0.252 | 1.03x |
| 64 | `ZVRANK` middle member | 0.160 | 0.182 | 0.88x |
| 256 | `ZVSCORE` existing middle member | 0.290 | 0.250 | 1.16x |
| 256 | `ZVRANK` middle member | 0.250 | 0.190 | 1.32x |
| 1024 | `ZVSCORE` existing middle member | 0.392 | 0.254 | 1.54x |
| 1024 | `ZVSCORE` missing member | 0.368 | 0.148 | 2.49x |
| 1024 | `ZVRANK` middle member | 0.538 | 0.200 | 2.69x |
| 1024 | no-op `ZVADD` update | 0.730 | 0.580 | 1.26x |
| 4096 | `ZVSCORE` existing middle member | 0.864 | 0.256 | 3.38x |
| 4096 | `ZVSCORE` missing member | 1.046 | 0.150 | 6.97x |
| 4096 | `ZVRANK` middle member | 1.894 | 0.208 | 9.11x |
| 4096 | no-op `ZVADD` update | 1.220 | 0.596 | 2.05x |

Dimension-16 results show the same scaling for misses, rank, and updates;
reply formatting dominates successful score lookups there. At 4096 members,
dimension-16 compact was still about 7.36x slower for a missing-member score
lookup, 9.44x slower for rank, and 1.63x slower for a no-op update.

Thus compact is a real CPU/memory tradeoff, not a free win. Linear lookup is
consistent with the general compact-encoding tradeoff (scalar listpack lookup
is also linear), and the 4096-entry hard cap bounds the worst case, but that
cap is currently arbitrary rather than evidence-based. The default 128-entry
threshold inherited from scalar ZSET keeps the common case in a reasonable
range. Even then, compact is not listpack-like memory efficiency: at 64
members it uses about 1.7x scalar listpack ZSET memory at dimension 1 and much
more at higher dimensions. Whether this second representation belongs in an
upstream implementation remains an open design question; a real packed
encoding or no compact encoding at all may be preferable.

## Overall assessment

This branch is now a substantially validated fork PoC, but it is not an
upstream-merge-ready proposal. The local evidence supports the correctness of
the implementation within the MSYS environment, including persistence,
replication negotiation, module type visibility, compact/btree consistency,
and broad integration coverage. It does not establish production performance
or portability because Linux/epoll, ASan, valgrind/instruction-level evidence,
and a clean full Linux integration run are still missing.

The performance case for the new type is weaker than the earliest aggregate
numbers suggested. `ZVMSCORE` batch lookup is a real but modest improvement;
large ZV set-operation wins are partly reproducible in scalar ZSET by removing
avoidable copying and inserting results in sorted order. The most promising
upstream follow-up may therefore be the independent scalar-ZSET set-operation
optimization, not immediate adoption of ZVSET itself.

The memory case is also unfavorable in important regimes. Large dimension-1
btree ZVSETs are close to scalar btree ZSETs, but small keys are much larger
than scalar listpack ZSETs and memory grows rapidly with dimension count. The
compact representation saves memory relative to the ZV btree representation,
yet it is still not listpack-like and carries linear member-lookup cost. A
production design would need a clearer encoding story, a smaller API surface,
formal RDB allocation, and a stronger justification for multidimensional
lexicographic ordering as a native type.

## Main upstream-design concerns

1. API surface: 38 command names is large for a new experimental type.
   Redundant range compatibility wrappers are a candidate for removal unless
   compatibility is an explicit requirement.
2. Implementation size: `t_zvset.c`, `zvset.c`, command JSON, tests, and
   benchmark utilities make the branch large even after unrelated workflow
   changes were removed.
3. Encoding design: compact representation is neither a true listpack nor a
   separate object encoding. This is probably the weakest structural part of
   the current design.
4. `OrderedIndex` abstraction mismatch: scalar score conversion is now
   shared, but the architectural shape is still duplicated because multi-score
   packed keys do not fit the current single-score abstraction.
5. RDB allocation: type 24 / RDB 82 are locally consistent but require formal
   upstream allocation.
6. Documentation: concise command reference pages now exist for all 38
   command names, plus a vector sorted-set topic page. They are suitable for
   review but still need upstream editorial review if the API changes.
7. `ZVQUERY` is not a multidimensional secondary index. Lexicographic order
   can bound only dimension zero; filters on later dimensions are residual
   predicates evaluated while scanning that bounded prefix. Selective filters
   on non-leading dimensions can therefore scan most or all of the key.
8. Platform evidence: Linux/epoll, production io-threads, ASan, valgrind or
   instruction-level measurements are still missing.

## Reproduction notes

Benchmark helpers live under `utils/zv_*` and `utils/zset_*`. The PoC-specific
GitHub Actions workflow was removed from the branch because fork Actions were
not usable and upstream should not carry a one-off experimental workflow.
Benchmarks should be run manually or moved to a suitable shared benchmark
framework before upstream review.

Useful local validation commands:

```sh
make -j12
./runtest --single unit/type/zvset --single integration/zvset-durability
./runtest --single unit/type/zset
./runtest --single unit/io-threads
./runtest-moduleapi --single unit/moduleapi/zset
```

On MSYS, `runtest-moduleapi` tries to build every test module with raw `ld`
and can fail before running the selected file. The focused module validation
above instead built only the zset module and invoked the harness directly:

```sh
make -C tests/modules zset.so LD=gcc
tclsh tests/test_helper.tcl --moduleapi --single unit/moduleapi/zset
```

The Cygwin/MSYS paused-process detection fix in `tests/support/util.tcl` is
required for many process-control tests on this platform. It uses
`/proc/<pid>/stat` where available and retains the existing `ps` fallback for
macOS and other platforms without `/proc`.
