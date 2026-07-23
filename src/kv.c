#include <kv.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

#define TOMBSTONE 0x1

size_t hash(char *val, int capacity){
    size_t hash = 0xf1337abcd12ef;

    while(*val){
        hash ^= *val;
        hash = hash << 8;
        hash += *val;
        val++;
    }
    

    return hash % capacity;
}

//fn kv_put
//params:
//  - db: a pointer to the db,
//  - key: a pointer to the key value
//  - value: a pointer to value itself.
//
//returns: 
// the index of key, otherwise on error, returns -1 on not found return -2
int kv_put(kv_t *db, char *key, char *value){
    if (!db || !key || !value) return -1;
    
    size_t idx = hash(key, db->capacity);

    for (int i = 0; i< db->capacity - 1; i++){
        size_t real_idx = (idx + i) % db->capacity;
        kv_entry_t *entry = &db->entries[real_idx];

        if (entry->key && 
            entry->key != (void*)TOMBSTONE &&
            !strcmp(entry->key, key)){
            char *newval = strdup(value);
            if (!newval) return -1;
            entry->value = newval;
        }

        if (!entry->key || entry->key == (void*)TOMBSTONE){
            char *newval = strdup(value);

            char *newkey = strdup(key);
            if (!newval || !newkey){
                free(newkey);
                free(newval);
                return -1;
                }
            entry->value = newval;
            entry->key = newkey;
            db->count++;
            return real_idx;
        }
    }
    return -2;
}

int kv_print(kv_t *db) {
    if(db == NULL) return -1;

    int printed_count = 0;

    for(int i = 0; i < db->capacity; i++) {
        if (db->entries[i].key) {
                printf("[%d] %s: %s\n",
                    i,
                    db->entries[i].key, 
                    db->entries[i].value);
                printed_count++;
        }
    }
    return printed_count;
}


kv_t *kv_init(size_t capacity) {
    if (capacity == 0) return NULL;

    kv_t *table = malloc(sizeof(kv_t));
    if (table == NULL) return NULL;

    table->capacity = capacity;
    table->count = 0;

    table->entries = calloc(sizeof(kv_entry_t), capacity);
    if (table->entries == NULL) return NULL;

    return table;
}