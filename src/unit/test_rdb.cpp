/*
 * Copyright (c) Valkey Contributors
 * All rights reserved.
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "generated_wrappers.hpp"

extern "C" {
#include "rdb.h"
#include "server.h"
}

TEST(RdbTest, ZvsetObjectTypeRequiresRdb82) {
    robj *o = createZvsetObject(1);
    ASSERT_EQ(rdbGetObjectType(o, RDB_VERSION), RDB_TYPE_ZVSET);
    ASSERT_EQ(rdbGetObjectType(o, 82), RDB_TYPE_ZVSET);
    ASSERT_EQ(rdbGetObjectType(o, 81), -1);
    decrRefCount(o);
}

TEST(RdbTest, ReplicaRdbVersionUsesReleaseCompatibility) {
    client c = {};
    ClientReplicationData repl_data = {};
    c.repl_data = &repl_data;
    repl_data.replica_capa = REPLICA_CAPA_EOF;

    repl_data.replica_version = 0x090105;
    ASSERT_EQ(replicaRdbVersion(&c), 80);
    repl_data.replica_version = 0x090200;
    ASSERT_EQ(replicaRdbVersion(&c), 81);
    repl_data.replica_version = 0x090299;
    ASSERT_EQ(replicaRdbVersion(&c), 81);
    repl_data.replica_version = 0x090300;
    ASSERT_EQ(replicaRdbVersion(&c), 82);
    repl_data.replica_version = 0x0a0000;
    ASSERT_EQ(replicaRdbVersion(&c), 82);
    repl_data.replica_version = 0x080000;
    ASSERT_EQ(replicaRdbVersion(&c), 11);
    repl_data.replica_version = 0;
    ASSERT_EQ(replicaRdbVersion(&c), 11);

    repl_data.replica_capa = 0;
    ASSERT_EQ(replicaRdbVersion(&c), RDB_VERSION);
}
