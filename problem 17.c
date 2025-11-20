#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define ALPHABET_SIZE 26

typedef struct TrieNode {
    struct TrieNode* children[ALPHABET_SIZE];
    bool isEndOfWord;
} TrieNode;
TrieNode* getNode() {
    TrieNode* node = (TrieNode*)malloc(sizeof(TrieNode));
    node->isEndOfWord = false;
    for (int i = 0; i < ALPHABET_SIZE; i++)
        node->children[i] = NULL;
    return node;
void insert(TrieNode* root, const char* key) {
    TrieNode* node = root;
    while (*key) {
        int index = *key - 'a';
        if (node->children[index] == NULL)
            node->children[index] = getNode();
        node = node->children[index];
        key++;
    }
    node->isEndOfWord = true;
}
bool search(TrieNode* root, const char* key) {
    TrieNode* node = root;
    while (*key) {
        int index = *key - 'a';
        if (node->children[index] == NULL)
            return false;
        node = node->children[index];
        key++;
    }
    return node->isEndOfWord;
}
void freeTrie(TrieNode* node) {
    if (!node) return;
    for (int i = 0; i < ALPHABET_SIZE; i++)
        freeTrie(node->children[i]);
    free(node);
}
int main() {
    TrieNode* root = getNode();
    insert(root, "apple");
    insert(root, "app");
    insert(root, "banana");
    printf("Search apple: %s\n", search(root, "apple") ? "Found" : "Not Found");
    printf("Search app: %s\n", search(root, "app") ? "Found" : "Not Found");
    printf("Search appl: %s\n", search(root, "appl") ? "Found" : "Not Found");
    printf("Search banana: %s\n", search(root, "banana") ? "Found" : "Not Found");
    printf("Search band: %s\n", search(root, "band") ? "Found" : "Not Found");

    freeTrie(root);

    return 0;
}
}

