#ifndef BST_H
#define BST_H

#include <functional>
#include <cstring>

struct ScoreNode {
    int score;
    char name[20];
    ScoreNode* left;
    ScoreNode* right;

    ScoreNode(int s, const char* n) : score(s), left(nullptr), right(nullptr) {
        strncpy(name, n, sizeof(name) - 1);
        name[sizeof(name) - 1] = '\0';
    }
};

class LeaderboardBST {
public:
    ScoreNode* root;

    LeaderboardBST() : root(nullptr) {}

    void insert(int score, const char* name) {
        root = insertRec(root, score, name);
    }

    ScoreNode* insertRec(ScoreNode* node, int score, const char* name) {
        if (!node) return new ScoreNode(score, name);
        if (score > node->score) {
            node->right = insertRec(node->right, score, name);
        } else {
            node->left = insertRec(node->left, score, name);
        }
        return node;
    }

    void inOrder(ScoreNode* node, std::function<void(int, const char*)> callback) {
        if (node) {
            inOrder(node->right, callback); // Descending order
            callback(node->score, node->name);
            inOrder(node->left, callback);
        }
    }

    ~LeaderboardBST() {
        clear(root);
    }

    void clear(ScoreNode* node) {
        if (node) {
            clear(node->left);
            clear(node->right);
            delete node;
        }
    }
};

#endif // BST_H