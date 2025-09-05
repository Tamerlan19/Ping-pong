
#include <stdio.h>

void table(int h, int v, int level, int score_a, int score_b, int ball_x, int ball_y, int rocket1_x,
           int rocket1_y, int rocket2_x, int rocket2_y);
int ball_show(int x, int y, int ball_x, int ball_y);
int rocket1_show(int i, int j, int rocket1_x, int rocket1_y);
int rocket2_show(int i, int j, int rocket1_x, int rocket1_y);
void ball_move(int HORIZONTAL, int VERTICAL, int *vector_x, int *vector_y, int *score_a, int *score_b,
               int *ball_x, int *ball_y, int rocket1_x, int rocket1_y, int rocket2_x, int rocket2_y);
void rocket_move(int VERTICAL, int *rocket1_y, int *rocket2_y);
void rocket_move_2(int VERTICAL, char c, int *rocket1_y, int *rocket2_y);
void ball_start(int HORIZONTAL, int VERTICAL, int a, int *x, int *y, int *ball_x, int *ball_y);
void check_score();
int mod_getchar();
void set_keypress();

int main() {
    const int HORIZONTAL = 80;
    const int VERTICAL = 25;
    int ball_x = HORIZONTAL / 2;
    int ball_y = VERTICAL / 2;
    int level = 1;
    int score_a = 0;
    int score_b = 0;
    int vector_x = 1;
    int vector_y = 1;

    int rocket1_x = 1;
    int rocket1_y = 13;
    int rocket2_x = HORIZONTAL - 1;
    int rocket2_y = 20;
    ball_start(HORIZONTAL, VERTICAL, 0, &vector_x, &vector_y, &ball_x, &ball_y);

    while (1) {
        printf("\33[0d\33[2J");
        ball_move(HORIZONTAL, VERTICAL, &vector_x, &vector_y, &score_a, &score_b, &ball_x, &ball_y, rocket1_x,
                  rocket1_y, rocket2_x, rocket2_y);
        table(HORIZONTAL, VERTICAL, level, score_a, score_b, ball_x, ball_y, rocket1_x, rocket1_y, rocket2_x,
              rocket2_y);
        check_score(&score_a, &score_b, &level);
        rocket_move(VERTICAL, &rocket1_y, &rocket2_y);
    }
    return 0;
}

void check_score(int *score_a, int *score_b, int *level) {
    if (*score_a == 21) {
        printf("\33[0d\33[2J");
        printf("Player 1 is win. Congratulations!!!!\n");
        *score_a = 0;
        *score_b = 0;
        *level = *level + 1;
    }
    if (*score_b == 21) {
        printf("\33[0d\33[2J");
        printf("Player 2 is win. Congratulations!!!!\n");
        *score_a = 0;
        *score_b = 0;
        *level = *level + 1;
    }
}

void table(int h, int v, int level, int score_a, int score_b, int ball_x, int ball_y, int rocket1_x,
           int rocket1_y, int rocket2_x, int rocket2_y) {
    const char h_line = '_';       // Horizontal line
    const char v_line = '|';       // Vertical line
    const char center_line = ':';  // Central line
    const char ball = 'o';         // Ball

    printf("\n");
    printf("=============================== Ping - pong game ===============================\n");
    printf("                                   LEVEL: %d\n", level);
    printf("Player 1: %d                             : Player 2: %d\n", score_a, score_b);
    for (int i = 0; i <= v; i++) {
        for (int j = 0; j <= h; j++) {
            if ((i == 0 || i == v) && j < h)
                printf("%c", h_line);
            else if ((i == 0 || i == v) && j == h)
                printf("%c\n", h_line);
            else if ((i > 0 && i < v) && j == 0)
                printf("%c", v_line);
            else if ((i > 0 && i < v) && j == h)
                printf("%c\n", v_line);
            else if ((i > 0 && i < v) && j == h / 2)
                if (ball_show(j, i, ball_x, ball_y))
                    printf("%c", ball);
                else
                    printf("%c", center_line);
            else if (ball_show(j, i, ball_x, ball_y))
                printf("%c", ball);
            else if (rocket1_show(j, i, rocket1_x, rocket1_y))
                printf("%c", '|');
            else if (rocket2_show(j, i, rocket2_x, rocket2_y))
                printf("%c", '|');
            else
                printf("%c", ' ');
        }
    }
}

void rocket_move(int VERTICAL, int *rocket1_y, int *rocket2_y) {
    // table(HORIZONTAL, VERTICAL, level, score_a, score_b, ball_x, ball_y, rocket1_x, rocket1_y, rocket2_x,
    // rocket2_y) ; printf("\033[0;0f");

    printf("\033[K");
    char comand_key;
    comand_key = getchar();
    // if (scanf("%c\n", comand_key)==1){
    if ((comand_key == 'a' || comand_key == 'A') && (*rocket1_y > 1 + 1))
        *rocket1_y = *rocket1_y - 1;
    else if ((comand_key == 'z' || comand_key == 'Z') && (*rocket1_y < VERTICAL - 2))
        *rocket1_y = *rocket1_y + 1;
    else if ((comand_key == 'k' || comand_key == 'K') && (*rocket2_y > 1 + 1))
        *rocket2_y = *rocket2_y - 1;
    else if ((comand_key == 'm' || comand_key == 'M') && (*rocket2_y < VERTICAL - 2))
        *rocket2_y = *rocket2_y + 1;
    else if (comand_key == ' ')
        return;
    else {
        printf("\033[31;0f");  // Deelte inserted char
        rocket_move(VERTICAL, rocket1_y, rocket2_y);
    }
}

void ball_move(int HORIZONTAL, int VERTICAL, int *vector_x, int *vector_y, int *score_a, int *score_b,
               int *ball_x, int *ball_y, int rocket1_x, int rocket1_y, int rocket2_x, int rocket2_y) {
    if (*ball_x == 1 && !rocket1_show(*ball_x, *ball_y, rocket1_x, rocket1_y)) {
        *vector_y = *vector_y * -1;
        *score_b = +1;
        ball_start(HORIZONTAL, VERTICAL, 1, vector_x, vector_y, ball_x, ball_y);
    }

    if ((*ball_x == HORIZONTAL - 1) && !rocket2_show(*ball_x, *ball_y, rocket2_x, rocket2_y)) {
        *vector_y = *vector_y * -1;
        *score_a = +1;
        ball_start(HORIZONTAL, VERTICAL, 1, vector_x, vector_y, ball_x, ball_y);
    }

    if ((*ball_y == 1) || (*ball_y == VERTICAL - 1)) {
        *vector_y = *vector_y * -1;
    }

    if (rocket1_show(*ball_x, *ball_y, rocket1_x, rocket1_y)) {
        *vector_x = *vector_x * -1;
    }

    if (rocket2_show(*ball_x, *ball_y, rocket2_x, rocket2_y)) {
        *vector_x = *vector_x * -1;
    }

    *ball_x = *ball_x + *vector_x;
    *ball_y = *ball_y + *vector_y;
    // printf("Point: %d|%d. Vector: %d|%d",ball_x,ball_y, vector[0], vector[1]);
}

void ball_start(int HORIZONTAL, int VERTICAL, int t, int *vector_x, int *vector_y, int *ball_x, int *ball_y) {
    *ball_y = VERTICAL / 2 + 1;
    *ball_x = HORIZONTAL / 2 + 1;

    if (t == 0) {
        *vector_x = *vector_x * -1;
        *vector_y = *vector_y * -1;
    } else {
        *vector_y = *vector_y * -1;
    }
}

int ball_show(int x, int y, int ball_x, int ball_y) {
    if (x == ball_x && y == ball_y) return 1;
    return 0;
}

int rocket1_show(int i, int j, int rocket1_x, int rocket1_y) {
    if (j <= rocket1_y + 1 && i == rocket1_x && j >= rocket1_y - 1) return 1;
    return 0;
}

int rocket2_show(int i, int j, int rocket2_x, int rocket2_y) {
    if (j <= rocket2_y + 1 && i == rocket2_x && j >= rocket2_y - 1) return 1;
    return 0;
}
