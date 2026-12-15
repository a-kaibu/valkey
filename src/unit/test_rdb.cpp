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
