
//#define offsetof(TYPE, MEMBER) ((size_t) &((TYPE*)0)->MEMBER)
#define container_of(ptr, type, member)                            \
    __extension__({                                                \
        const __typeof__(((type *) 0)->member) *(__pmember) = (ptr); \
        (type *) ((char *) __pmember - offsetof(type, member));    \
    })

typedef struct node {
    struct node *child[3];
} node_t;

typedef struct data {
    bool end;
    node_t trie_node;
} data_t;

typedef struct {
    int order;
    int index;
    node_t root;
    data_t *head_list[100];
} Trie;



Trie* trieCreate() {
    Trie *obj = malloc(sizeof(Trie));
    memset(obj, 0, sizeof(Trie));
    return obj;
}

data_t* alloc(Trie* obj) {
    data_t *ret;
    if (obj->index == 0) {
        obj->head_list[obj->order] = calloc(1<<(obj->order+3), sizeof(data_t));
    }
    ret = obj->head_list[obj->order] + obj->index;
    obj->index++;
    if (obj->index == (1<<(obj->order+3))) {
        obj->index = 0;
        obj->order++;
    }
    return ret;
}

void trieInsert(Trie* obj, char* word) {
        node_t *ptr = &(obj->root);
        while (*word != '\0') {
            int i =(*word) - 'a';
            for (int j = 0; j < 3; ++j) {
                if (ptr->child[i%3] == NULL) {
                    data_t *newptr = alloc(obj);
                    ptr->child[i%3] = &(newptr->trie_node);
                }
                ptr = (node_t*) ptr->child[i%3];
                i /= 3;
            }
            word++;
        }
        data_t *tmp = (data_t*) container_of(ptr, data_t, trie_node);
        tmp->end = true;
}

bool trieSearch(Trie* obj, char* word) {
        node_t *ptr = &(obj->root);
        while (*word != '\0') {
            int i =(*word) - 'a';
            for (int j = 0; j < 3; ++j) {
                if (ptr->child[i%3] == NULL) {
                    return false;
                }
                ptr = (node_t*) ptr->child[i%3];
                i /= 3;
            }
            word++;
        }
        data_t *tmp = (data_t*) container_of(ptr, data_t, trie_node);
        return tmp->end;
}

bool trieStartsWith(Trie* obj, char* prefix) {
        node_t *ptr = &(obj->root);
        while (*prefix != '\0') {
            int i =(*prefix) - 'a';
            for (int j = 0; j < 3; ++j) {
                if (ptr->child[i%3] == NULL) {
                    return false;
                }
                ptr = (node_t*) ptr->child[i%3];
                i /= 3;
            }
            prefix++;
        }
        return true;
}

void trieFree(Trie* obj) {
    while (obj->order > 0) {
        free(obj->head_list[--(obj->order)]);
    }
    free(obj);
}
