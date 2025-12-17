#ifndef QUESTION_H
#define QUESTION_H

struct Question {
    int id;
    char text[200];
    char options[4][100];
    char correct; // 'A', 'B', 'C', 'D'
    char topic[50];
    int difficulty; // 1-3
};

#endif // QUESTION_H