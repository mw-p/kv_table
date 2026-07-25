#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <kv.h>


int main() {
    kv_t *db = kv_init(4);
    kv_put(db, "name1", "alice");
    kv_put(db, "name2", "alice1");
    kv_put(db, "name3", "alice2");
    kv_put(db, "name4", "alice3");
    kv_put(db, "name5", "alice4");

    kv_print(db);

    kv_free(db);
}