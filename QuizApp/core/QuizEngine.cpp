#include "../datastructures/LinkedList.h"
#include "../datastructures/Stack.h"
#include "../datastructures/Queue.h"
#include "../datastructures/BST.h"
#include "../filehandling/FileManager.h"
#include <cstring>

extern QuestionList g_questions;
static QuestionStack g_undoStack;
static AttemptQueue g_attemptQueue;
static LeaderboardBST g_leaderboard;

int calculateScore(QNode* selectedAnswers, int count) {
    int correct = 0;
    QNode* curr = g_questions.head;
    QNode* sel = selectedAnswers;
    int i = 0;
    while (curr && i < count) {
        if (curr->data.correct == sel->data.correct) {
            correct++;
        }
        curr = curr->next;
        sel = sel->next;
        i++;
    }
    return correct;
}

void submitQuiz(const char* studentName, QNode* answers, int total) {
    int score = calculateScore(answers, total);

    // Save to queue and leaderboard
    Attempt attempt;
    strncpy(attempt.name, studentName, sizeof(attempt.name) - 1);
    attempt.name[sizeof(attempt.name) - 1] = '\0';
    attempt.score = score;
    g_attemptQueue.enqueue(attempt);
    g_leaderboard.insert(score, studentName);

    // Save scores
    FileManager::saveScores("data/scores.txt", g_leaderboard);
}

// For GUI to get question count
int getQuestionCount() {
    int count = 0;
    QNode* curr = g_questions.head;
    while (curr) {
        count++;
        curr = curr->next;
    }
    return count;
}

// Get question by index (0-based)
Question* getQuestionByIndex(int index) {
    QNode* curr = g_questions.head;
    int i = 0;
    while (curr && i < index) {
        curr = curr->next;
        i++;
    }
    return curr ? &(curr->data) : nullptr;
}