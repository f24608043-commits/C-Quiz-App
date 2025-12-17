#include "../datastructures/LinkedList.h"
#include "../datastructures/BST.h"
#include <cstdio>
#include <cstring>
#include <cstdlib>

namespace FileManager {

void saveQuestions(const char* filename, QuestionList& list) {
    FILE* file = fopen(filename, "w");
    if (!file) return;

    QNode* curr = list.head;
    while (curr) {
        fprintf(file, "%d|%s|%s|%s|%s|%s|%c|%s|%d\n",
            curr->data.id,
            curr->data.text,
            curr->data.options[0],
            curr->data.options[1],
            curr->data.options[2],
            curr->data.options[3],
            curr->data.correct,
            curr->data.topic,
            curr->data.difficulty
        );
        curr = curr->next;
    }
    fclose(file);
}

void loadQuestions(const char* filename, QuestionList& list) {
    FILE* file = fopen(filename, "r");
    if (!file) return;

    char line[500];
    while (fgets(line, sizeof(line), file)) {
        // Remove newline
        line[strcspn(line, "\n")] = 0;

        Question q;
        char* token = strtok(line, "|");
        if (!token) continue;
        q.id = atoi(token);

        token = strtok(NULL, "|");
        if (token) strncpy(q.text, token, sizeof(q.text) - 1);

        for (int i = 0; i < 4; i++) {
            token = strtok(NULL, "|");
            if (token) strncpy(q.options[i], token, sizeof(q.options[i]) - 1);
        }

        token = strtok(NULL, "|");
        if (token) q.correct = token[0];

        token = strtok(NULL, "|");
        if (token) strncpy(q.topic, token, sizeof(q.topic) - 1);

        token = strtok(NULL, "|");
        if (token) q.difficulty = atoi(token);

        list.insert(q);
    }
    fclose(file);
}

void saveScores(const char* filename, LeaderboardBST& leaderboard) {
    FILE* file = fopen(filename, "w");
    if (!file) return;

    // Helper to write to file
    auto writeScore = [file](int score, const char* name) {
        fprintf(file, "%s|%d\n", name, score);
    };

    leaderboard.inOrder(leaderboard.root, writeScore);
    fclose(file);
}

void loadScores(const char* filename, LeaderboardBST& leaderboard) {
    FILE* file = fopen(filename, "r");
    if (!file) return;

    char line[100];
    while (fgets(line, sizeof(line), file)) {
        line[strcspn(line, "\n")] = 0;
        char* name = strtok(line, "|");
        char* scoreStr = strtok(NULL, "|");
        if (name && scoreStr) {
            int score = atoi(scoreStr);
            leaderboard.insert(score, name);
        }
    }
    fclose(file);
}

} // namespace FileManager