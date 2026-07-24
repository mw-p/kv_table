#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <kv.h>


int main() {
    kv_t *db = kv_init(4);
    kv_put(db, "name", "alice");
    kv_put(db, "name", "alice1");
    kv_put(db, "name", "alice2");
    kv_put(db, "name", "alice3");
    kv_put(db, "name", "alice4");

    kv_print(db);
    assert(strcmp(kv_get(db, "name"), "alice") == 0);
    assert(kv_get(db, "missing") == NULL);

    kv_free(db);
}