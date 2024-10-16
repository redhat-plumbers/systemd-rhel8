/* SPDX-License-Identifier: LGPL-2.1-or-later */

#include "hashmap.h"
#include "journal-header-util.h"
#include "log.h"
#include "strv.h"
#include "tests.h"

static void test_header_put(void) {
        _cleanup_ordered_hashmap_free_ OrderedHashmap *headers = NULL;

        log_info("/* %s */", __func__);

        assert_se(header_put(&headers, "NewName", "Val") > 0);
        assert_se(header_put(&headers, "Name", "FirstName") > 0);
        assert_se(header_put(&headers, "Name", "Override") > 0);
        assert_se(header_put(&headers, "Name", "FirstName") == 0);
        assert_se(header_put(&headers, "InvalidN@me", "test") == -EINVAL);
        assert_se(header_put(&headers, "Name", NULL) == -EINVAL);
        assert_se(header_put(&headers, NULL, "Value") == -EINVAL);
        assert_se(header_put(&headers, "Name", "") > 0);
        assert_se(header_put(&headers, "", "Value") == -EINVAL);

        assert_se(strv_equal(ordered_hashmap_get(headers, "NewName"), STRV_MAKE("Val")));
        assert_se(strv_equal(ordered_hashmap_get(headers, "Name"), STRV_MAKE("FirstName", "Override", "")));
}

int main(int argc, char *argv[]) {
        log_set_max_level(LOG_DEBUG);
        log_parse_environment();
        log_open();

        test_header_put();

        return 0;
}
