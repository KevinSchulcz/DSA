#include "hashTable.h"

int main(void)
{
    ht_hash_table *ht = ht_new();

    ht_insert(ht, "a", "start");
    ht_print(ht);

    ht_insert(ht, "a", "final");
    ht_print(ht);

    ht_insert(ht, "jksdfjk", "sdfsd");
    ht_insert(ht, "adubcv", "mnsedfbc");
    ht_print(ht);

    ht_delete(ht, "a");
    ht_print(ht);

    ht_delete_hash_table(ht);
}