#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define HASH_SIZE 10007

typedef struct Node {
    int key;
    char *value;
    struct Node *prev;
    struct Node *next;
} Node;

typedef struct HashEntry {
    int key;
    Node *node;
    struct HashEntry *next;
} HashEntry;

typedef struct Cache {
    int capacity;
    int count;
    Node *head;
    Node *tail;
    HashEntry *table[HASH_SIZE];
}Cache;

char *copyString(const char *str){
    char *copy = malloc(strlen(str)+1);
    if(copy==NULL) exit(EXIT_FAILURE);
    strcpy(copy,str);
    return copy;
}

unsigned int hashKey(int key){
    return (unsigned int)key % HASH_SIZE;
}
Node *findNode (Cache *cache, int key){
    unsigned int index  = hashKey(key);
    HashEntry *entry = cache->table[index];

    while(entry != NULL){
        if(entry->key == key) return entry->node;

        entry = entry->next;
    }
    return NULL;
}

void hashInsert(Cache *cache, int key, Node *node){
    unsigned int index = hashKey(key);

    HashEntry *entry = malloc(sizeof(HashEntry));
    if(entry == NULL) exit(EXIT_FAILURE);

    entry->key = key;
    entry->node = node;
    entry->next = cache->table[index];

    cache->table[index] = entry;
}

void hashDelete(Cache *cache, int key){
    unsigned int index = hashKey(key);
    HashEntry *entry = cache-> table[index];
    HashEntry *prev = NULL;

    while(entry!= NULL){
        if(entry->key == key){
            if(prev==NULL) cache ->table[index] = entry->next;
            else prev->next = entry->next;

            free(entry);
            return;
        }
        prev = entry;
        entry = entry->next;
    }
}

void removeNode(Cache *cache, Node *node){
    if(node->prev != NULL) node->prev->next = node->next;
    else cache->head = node->next;

    if(node->next != NULL) node->next->prev = node->prev;
    else cache->tail = node->prev;

    node->prev = NULL;
    node->next = NULL;
}

void insertFront(Cache *cache, Node *node){
    node->prev = NULL;
    node->next = cache->head;
    if(cache->head !=NULL) cache->head->prev = node;
    else cache->tail = node;

    cache->head = node;
}

void moveTofront(Cache *cache, Node *node){
    if(cache->head == node) return;

    removeNode(cache, node);
    insertFront(cache, node);
}

Cache *createCache(int capacity){
    Cache *cache = calloc(1, sizeof(Cache));
    if(cache == NULL) exit(EXIT_FAILURE);

    cache->capacity = capacity;
    cache->count =0;
    cache->head = NULL;
    cache->tail = NULL;

    return cache;
}
char *get(Cache *cache, int key){
    Node *node = findNode(cache, key);
    if(node==NULL) return NULL;

    moveTofront(cache, node);
    return node->value;
}

void put(Cache *cache, int key, const char *value){
    Node *node = findNode(cache, key);
    if(node!=NULL){
        free(node->value);
        node->value = copyString(value);
        moveTofront(cache, node);
        return;
    }
    if(cache->count == cache->capacity){
        Node *lru = cache->tail;
        hashDelete(cache, lru->key);
        removeNode(cache, lru);

        free(lru->value);
        free(lru);

        cache->count--;
    }

    Node *newNode = malloc(sizeof(Node));
    if(newNode == NULL) exit(EXIT_FAILURE);

    newNode->key = key;
    newNode->value = copyString(value);
    newNode->prev = NULL;
    newNode->next = NULL;

    insertFront(cache, newNode);
    hashInsert(cache, key, newNode);

    cache->count++;
}

void destroyCache(Cache *cache){
    Node *node = cache->head;
    while(node != NULL){
        Node *next = node->next;
        free(node->value);
        free(node);
        node = next;
    }
    for(int i=0; i < HASH_SIZE; i++){
        HashEntry *entry = cache->table[i];
        while(entry != NULL){
            HashEntry *next = entry->next;
            free(entry);
            entry = next;
        }
    }
    free(cache);
}

int main(){
    Cache *cache = NULL;
    char command[20];
    char value[256];
    int key, capacity;

    while(scanf("%19s", command)==1){
        if(strcmp(command,"createCache")==0){
            scanf("%d", &capacity);
            if(capacity <=0){
                printf("Invalid capacity\n");
                continue;
            }
            if(cache!=NULL) destroyCache(cache);
            cache = createCache(capacity);
        }
        else if(strcmp(command, "put")==0){
            scanf("%d %255s", &key, value);
            if(cache!=NULL) put(cache, key , value);
        }
        else if (strcmp(command,"get")==0){
            scanf("%d",&key);
            if(cache!=NULL){
                char *result = get(cache, key);
                if(result != NULL) printf("%s\n", result);
                else printf("NULL\n");
            } else{
                printf("NULL\n");
            }
        }
        else if(strcmp(command, "exit")==0){
            break;
        }
    }
    if(cache!=NULL) destroyCache(cache);

    return 0;
}