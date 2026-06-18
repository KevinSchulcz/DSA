#ifndef HASH_TABLE_H
#define HASH_TABLE_H

// ISSUES:
//  - No check or protocol if mem alloc fails 

typedef struct ht_item
{
    char *key;
    char *value;
} ht_item;

typedef struct ht_hash_table
{
    int size;
    int count;
    ht_item **items;
} ht_hash_table;

// Helper functions - won't need from outside hashtable.c (CHECK IF STATIC MAKES SENSE TO DECLARE HERE)
static ht_item *ht_new_item(const char *key, const char *val);
static void ht_delete_item(ht_item *item);
static int ht_hash(const char *string, const int prime, const int range); // better var name for range?
static int ht_get_hash(const char *string, const int num_buckets, const int collisions);
static ht_hash_table *ht_new_sized(const int base_size);
static void ht_resize(ht_hash_table *hash_table, const int base_size);
static void ht_resize_larger(ht_hash_table *hash_table);
static void ht_resize_smaller(ht_hash_table *hash_table);

// User API 
ht_hash_table *ht_new(void);
void ht_delete_hash_table(ht_hash_table *hash_table);
void ht_insert(ht_hash_table *hash_table, const char *key, const char *val);
char *ht_search(ht_hash_table *hash_table, const char *key);
void ht_delete(ht_hash_table *hash_table, const char *key);
void ht_print(ht_hash_table *hash_table);

#endif