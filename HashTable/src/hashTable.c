#include "hashTable.h"

#include "prime.h"

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <math.h>

// Used to represent a deleted item
//  Otherwise our insert/search algo will break
static ht_item HT_DELETED = {NULL, NULL};

// Starting base size of a created hash table
static const int HT_INIT_BASE_SIZE = 50;

// Primes used in hashing function, needs to be larger
//  than the size of the alphabet (ASCII = 128chars)
static const int HT_PRIME_A = 131;
static const int HT_PRIME_B = 151;

//
// Helper Functions
//

static ht_item *ht_new_item(const char *key, const char *val)
{
    ht_item *item = malloc(sizeof(ht_item));
    item->key     = strdup(key);
    item->value   = strdup(val);
    
    return item;
}

static void ht_delete_item(ht_item *item)
{
    free(item->key);
    free(item->value);
    free(item);
}

static int ht_hash(const char *string, const int prime, const int range)
{
    long hash = 0;
    const int string_len = strlen(string);  // possible exploit need a valid string with \0
    
    for (int i = 0; i < string_len; i++)
    {
        hash += (long)(pow(prime, string_len - (i + 1)) * string[i]);
        hash = hash % range;
    }

    return (int)hash;
}

static int ht_get_hash(const char *string, const int num_buckets, const int collisions)
{
    const int hash_a = ht_hash(string, HT_PRIME_A, num_buckets);
    
    if (collisions == 0)
        return hash_a;

    const int hash_b = ht_hash(string, HT_PRIME_B, num_buckets - 1); // cannot have hash_b+1 be a multiple of num_buckets b.c. of % in next line
    
    return (hash_a + (collisions * (hash_b + 1))) % num_buckets;    // hashb+1 so we dont keep trying the same hash if hashb=0
}

static ht_hash_table *ht_new_sized(const int base_size)
{
    ht_hash_table *hash_table = malloc(sizeof(ht_hash_table));

    hash_table->size = next_prime(base_size);
    hash_table->count = 0;
    hash_table->items = calloc((size_t)hash_table->size, sizeof(ht_item *));

    return hash_table;
}

static void ht_resize(ht_hash_table *hash_table, const int base_size)
{
    if (base_size < HT_INIT_BASE_SIZE)
        return;
    
    ht_hash_table *tmp_hash_table = ht_new_sized(base_size);
    for (int i = 0; i < hash_table->size; i++)
    {
        if (hash_table->items[i] != NULL && hash_table->items[i] != &HT_DELETED)
            ht_insert(tmp_hash_table, hash_table->items[i]->key, hash_table->items[i]->value);
    }

    // Swap old ht's contents with tmp ht's
    int tmp_size          = hash_table->size;
    hash_table->size      = tmp_hash_table->size;
    tmp_hash_table->size  = tmp_size;

    hash_table->count     = tmp_hash_table->count; // should be the same

    ht_item **tmp_items   = hash_table->items;
    hash_table->items     = tmp_hash_table->items;
    tmp_hash_table->items = tmp_items;

    ht_delete_hash_table(tmp_hash_table);
}

static void ht_resize_larger(ht_hash_table *hash_table)
{
    ht_resize(hash_table, hash_table->size * 2);
}

static void ht_resize_smaller(ht_hash_table *hash_table)
{
    ht_resize(hash_table, hash_table->size / 2);
}

//
// Public API
//

ht_hash_table *ht_new(void)
{
    return ht_new_sized(HT_INIT_BASE_SIZE);
}

void ht_delete_hash_table(ht_hash_table *hash_table)
{
    for (int i = 0; i < hash_table->size; i++)
    {
        if (hash_table->items[i] != NULL && hash_table->items[i] != &HT_DELETED)
            ht_delete_item(hash_table->items[i]);
    }
    
    free(hash_table->items);
    free(hash_table);
}

void ht_insert(ht_hash_table *hash_table, const char *key, const char *val)
{
    // Check if we should resize first (above 70% capacity)
    if ((hash_table->count * 100 / hash_table->size) > 70)
        ht_resize_larger(hash_table);

    ht_item *item = ht_new_item(key, val);
    int index     = ht_get_hash(item->key, hash_table->size, 0);
    
    ht_item * curr_item = hash_table->items[index];
    int collisions = 1;
    while (curr_item != NULL)
    {
        // FIX: now the issue is that if there is a deleted item
        //  we wont replace it with the new item
        //  NEED to find a solution to resolve this
        if (curr_item != &HT_DELETED && (strcmp(key, curr_item->key) == 0))
        {
            ht_delete_item(curr_item);
            hash_table->items[index] = item;
            return;
        }

        index     = ht_get_hash(item->key, hash_table->size, collisions);
        curr_item = hash_table->items[index];
        collisions++;
    }
    hash_table->items[index] = item;
    hash_table->count++;
}

char *ht_search(ht_hash_table *hash_table, const char *key)
{
    int index     = ht_get_hash(key, hash_table->size, 0);
    ht_item *item = hash_table->items[index];
    
    int collisions = 1;
    while (item != NULL)
    {
        if (item != &HT_DELETED && (strcmp(key, item->key) == 0))    // possible string exploit
            return item->value;
        
        index = ht_get_hash(key, hash_table->size, collisions);
        item  = hash_table->items[index];
        collisions++;
    }

    return NULL;
}

void ht_delete(ht_hash_table *hash_table, const char *key)
{
    // Check if we should shrink table (under 10% capacity)
    if ((hash_table->count * 100 / hash_table->size) < 10)
        ht_resize_smaller(hash_table);

    int index     = ht_get_hash(key, hash_table->size, 0);
    ht_item *item = hash_table->items[index];

    int collisions = 1;
    while (item != NULL)
    {
        if (item != &HT_DELETED && (strcmp(key, item->key) == 0))
        {
            ht_delete_item(item);
            hash_table->items[index] = &HT_DELETED;
            hash_table->count--;
            return;
        }

        index = ht_get_hash(key, hash_table->size, collisions);
        item  = hash_table->items[index];
        collisions++;
    }
}

void ht_print(ht_hash_table *hash_table)
{
    if (hash_table == NULL)
    {
        printf("Invalid Hashtable\n");
        return;
    }

    printf("|--------------------------------\n");
    printf("| Hashtable\n");
    printf("|--------------------------------\n");
    printf("| Size : %d\n", hash_table->size);
    printf("| Count: %d\n", hash_table->count);
    printf("|--------------------------------\n");

    for (int i = 0; i < hash_table->size; i++)
    {
        ht_item *item = hash_table->items[i];
        if (item != NULL && item != &HT_DELETED)
        {
            printf("| Key  : %s\n", item->key);
            printf("| Value: %s\n", item->value);
            printf("|--------------------------------\n");
        }
    }

    printf("\n");
}