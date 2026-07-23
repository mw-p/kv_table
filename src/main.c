#include <stdio.h>
#include <kv.h>


int main() {
    kv_t *table = kv_init(3);

    printf("%p \n", table);
    kv_put(table, "hihi", "haha");
    kv_put(table, "hehe", "hoho");
    kv_put(table, "lala", "hoho");
    
    kv_print(table);
    kv_entry_t *x = kv_get(table, "hihii");
    printf("\n\nPointer found: %p \n", x);
    if(x) {
        printf("key: %s value: %s\n", x->key, x->value);
    }
}