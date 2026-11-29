/*
 * Licensed to the Apache Software Foundation (ASF) under one
 * or more contributor license agreements.  See the NOTICE file
 * distributed with this work for additional information
 * regarding copyright ownership.  The ASF licenses this file
 * to you under the Apache License, Version 2.0 (the
 * "License"); you may not use this file except in compliance
 * with the License.  You may obtain a copy of the License at
 *
 *  http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing,
 * software distributed under the License is distributed on an
 * "AS IS" BASIS, WITHOUT WARRANTIES OR CONDITIONS OF ANY
 * KIND, either express or implied.  See the License for the
 * specific language governing permissions and limitations
 * under the License.
 */

#include <stdint.h>
#include <stdlib.h>
#include <controller/ble_ll_utils.h>
#include <testutil/testutil.h>

#define TEST_FREQ MYNEWT_VAL(OS_CPUTIME_FREQ)

static void
test_anchor_events(uint32_t itvl_us, uint32_t num_events)
{
    uint32_t anchor = 0x12345678;
    uint8_t anchor_rem_us = 0;
    uint16_t anchor_offset = 0;
    uint32_t event;
    uint8_t event_rem_us;
    uint32_t start = anchor;
    int64_t actual;
    int64_t expected;
    uint32_t n;

    for (n = 1; n <= num_events; n++) {
        anchor_offset++;
        ble_ll_utils_anchor_event_get(&anchor, &anchor_rem_us, &anchor_offset,
                                      itvl_us, &event, &event_rem_us);

        actual = (int64_t)(uint32_t)(event - start) * 1000000 +
                 (int64_t)event_rem_us * TEST_FREQ;
        expected = (int64_t)n * itvl_us * TEST_FREQ;

        TEST_ASSERT_FATAL(llabs(actual - expected) < 2 * TEST_FREQ,
                          "itvl %u us, event %u off by %lld us", itvl_us, n,
                          (long long)((actual - expected) / TEST_FREQ));
    }
}

TEST_CASE_SELF(ble_ll_anchor_test_padv_100ms)
{
    test_anchor_events(100000, 70000);
}

TEST_CASE_SELF(ble_ll_anchor_test_10ms)
{
    test_anchor_events(10000, 140000);
}

TEST_CASE_SELF(ble_ll_anchor_test_padv_max_itvl)
{
    test_anchor_events(0xffff * 1250, 300);
}

TEST_SUITE(ble_ll_anchor_test_suite)
{
    ble_ll_anchor_test_padv_100ms();
    ble_ll_anchor_test_10ms();
    ble_ll_anchor_test_padv_max_itvl();
}
