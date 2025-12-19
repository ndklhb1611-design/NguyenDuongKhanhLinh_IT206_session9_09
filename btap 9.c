#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>   

#define TOTAL_QUESTIONS 10
#define QUIZ_QUESTIONS 5

struct Question {
    char question[200];
    char options[4][100];
    char correct; // A, B, C, D
};

struct Player {
    char name[50];
    int score;
};

void initQuestions(struct Question q[]);
void playGame(struct Question q[], struct Player *p);
void saveScore(struct Player p);
void showRanking();

int main() {
    struct Question questions[TOTAL_QUESTIONS];
    struct Player player;

    initQuestions(questions);

    printf("Nhap ten nguoi choi: ");
    fgets(player.name, sizeof(player.name), stdin);
    player.name[strcspn(player.name, "\n")] = 0;

    playGame(questions, &player);

    saveScore(player);
    showRanking();

    return 0;
}

void initQuestions(struct Question q[]) {
    strcpy(q[0].question, " Il est midi. Le train va partir      un quart d'heure");
    strcpy(q[0].options[0], "A. depuis");
    strcpy(q[0].options[1], "B. pendant");
    strcpy(q[0].options[2], "C. dans");
    strcpy(q[0].options[3], "D. il y a");
    q[0].correct = 'B';

    strcpy(q[1].question, "Tu es fier de ta soeur?");
    strcpy(q[1].options[0], "A. Oui, je suis fier d'elle");
    strcpy(q[1].options[1], "B. Non, je n'en suis pas fier");
    strcpy(q[1].options[2], "C. Non, je ne suis pas fier de lui");
    strcpy(q[1].options[3], "D. Oui, j'en suis fier");
    q[1].correct = 'A';

    strcpy(q[2].question, "Pierre a dormi pendant       le cours de maths");
    strcpy(q[2].options[0], "A. tout");
    strcpy(q[2].options[1], "B. tous");
    strcpy(q[2].options[2], "C. toutes");
    strcpy(q[2].options[3], "D. toute");
    q[2].correct = 'A';

    strcpy(q[3].question, "Comment ce mot        -t-il?");
    strcpy(q[3].options[0], "A. a prononce");
    strcpy(q[3].options[1], "B. prononce");
    strcpy(q[3].options[2], "C. se prononce");
    strcpy(q[3].options[3], "D. prononcera");
    q[3].correct = 'C';

    strcpy(q[4].question,   "    incendie est dramatique");
    strcpy(q[4].options[0], "A. ce");
    strcpy(q[4].options[1], "B. cet");
    strcpy(q[4].options[2], "C. cette");
    strcpy(q[4].options[3], "D. ces");
    q[4].correct = 'B';

    strcpy(q[5].question, "Vous n'aimez pas la lecture? -       je l'aime");
    strcpy(q[5].options[0], "A. oui");
    strcpy(q[5].options[1], "B. si");
    strcpy(q[5].options[2], "C. non");
    strcpy(q[5].options[3], "D. mais oui");
    q[5].correct = 'B';

    strcpy(q[6].question, "Je veux chercher un objet     je ne me rappelle pas maintenant");
    strcpy(q[6].options[0], "A. qui");
    strcpy(q[6].options[1], "B. que");
    strcpy(q[6].options[2], "C. dont");
    strcpy(q[6].options[3], "D. ou");
    q[6].correct = 'B';

    strcpy(q[7].question, "S'il      , cela serait un miracle");
    strcpy(q[7].options[0], "A. le fait");
    strcpy(q[7].options[1], "B. le fera");
    strcpy(q[7].options[2], "C. le ferait");
    strcpy(q[7].options[3], "D. le faisait");
    q[7].correct = 'D';

    strcpy(q[8].question, "Nous ne ferons pas ce voyage si vous ne nous      pas");
    strcpy(q[8].options[0], "A. accompaginez");
    strcpy(q[8].options[1], "B. accompagnerez");
    strcpy(q[8].options[2], "C. accompagneriez");
    strcpy(q[8].options[3], "D. accompagnez");
    q[8].correct = 'D';

    strcpy(q[9].question, "On viendra te voir quand on    ce travail");
    strcpy(q[9].options[0], "A. aura fini");
    strcpy(q[9].options[1], "B. aurait fini");
    strcpy(q[9].options[2], "C. avait fini");
    strcpy(q[9].options[3], "D. ait fini");
    q[9].correct = 'A';
};

void playGame(struct Question q[], struct Player *p) {
    int used[TOTAL_QUESTIONS] = {0};
    char answer;
    p->score = 0;

    srand(time(NULL));

    for (int i = 0; i < QUIZ_QUESTIONS; i++) {
        int idx;
        do {
            idx = rand() % TOTAL_QUESTIONS;
        } while (used[idx]);
        used[idx] = 1;

        printf("\nCau %d: %s\n", i + 1, q[idx].question);
        for (int j = 0; j < 4; j++) {
            printf("%s\n", q[idx].options[j]);
        }

        do {
            printf("Nhap dap an (A-D): ");
            scanf(" %c", &answer);     
        
            answer = toupper(answer); 
        
            if (answer < 'A' || answer > 'D') {
                printf("Dap an khong hop le! Vui long nhap A, B, C hoac D.\n");
            }
        
        } while (answer < 'A' || answer > 'D');
        
        if (answer == q[idx].correct) {
            p->score++;
        }
    }
}

void saveScore(struct Player p) {
    FILE *f = fopen("score.txt", "a");
    if (f != NULL) {
        fprintf(f, "%s - %d\n", p.name, p.score);
        fclose(f);
    }
}

void showRanking() {
    FILE *f = fopen("score.txt", "r");
    char line[100];

    printf("\n---------- BANG XEP HANG ----------\n");
    if (f != NULL) {
        while (fgets(line, sizeof(line), f)) {
            printf("%s", line);
        }
        fclose(f);
    }
}
