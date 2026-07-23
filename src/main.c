#include <stdio.h>
#include <kv.h>


int main() {
    kv_t *table = kv_init(1024);

    printf("%p \n", table);
    kv_put(table, "hehe", "haha");
    kv_put(table, "hehe", "hoho");
    kv_put(table, "lala", "hoho");
    
    kv_print(table);

}