#include <kv.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

#define TOMBSTONE ((char *)0x1)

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
//  Fn puts new entrie to db.
//
//params:
//  - db: a pointer to the db,
//  - key: a pointer to the key value
//  - value: a pointer to value itself.
//
//returns: 
//  the index of key, otherwise on error, returns -1 on not found return -2
int kv_put(kv_t *db, char *key, char *value){
    if (!db || !key || !value) return -1;
    
    size_t idx = hash(key, db->capacity);

    for (size_t i = 0; i< db->capacity - 1; i++){
        size_t real_idx = (idx + i) % db->capacity;
        kv_entry_t *entry = &db->entries[real_idx];

        if (entry->key && 
            entry->key != TOMBSTONE &&
            !strcmp(entry->key, key)){
            char *newval = strdup(value);
            if (!newval) return -1;
            entry->value = newval;
            return real_idx;
        }

        if (!entry->key || entry->key == TOMBSTONE){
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

//fn: kv_print
//  Prints all entries in db.
//
//params:
//  -db: a pointer to db.
//
//returns:
//  number of printed entries or -1 while error occured
int kv_print(kv_t *db) {
    if(db == NULL) return -1;

    int printed_count = 0;

    for(size_t i = 0; i < db->capacity; i++) {
        if (db->entries[i].key) {
                printf("[%ld] %s: %s\n",
                    i,
                    db->entries[i].key, 
                    db->entries[i].value);
                printed_count++;
        }
    }
    return printed_count;
}

//fn kv_init
//  Initializes db with given cacity
//
//Parmas:
//  -capacity: capacity of db to be created
//
//Returns:
//  -pointer to db or NULL while error occured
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

char *kv_get(kv_t *db, char *key)
{
    if (!db || !key)
        return NULL;

    size_t original_idx = hash(key, db->capacity);

    for (size_t i = 0; i < db->capacity; i++) {
        size_t idx = (original_idx + i) % db->capacity;
        kv_entry_t *entry = &db->entries[idx];

        if (entry->key == NULL)
            return NULL;

        if (entry->key == TOMBSTONE)
            continue;

        if (strcmp(entry->key, key) == 0)
            return entry->value;
    }

    return NULL;
}

void kv_free(kv_t *db) {
    for(size_t i = 0; i< db->capacity; i++) {
        free(db->entries[i].key);
        free(db->entries[i].value);
    }
    free(db->entries);
    free(db);
    return;
}