#pragma once
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef uint8_t Card;
typedef struct {
    uint32_t moves;
    uint8_t suits, rows, done, count[10], hidden[10];
    Card pile[10][104], stock[50];
} Game;
typedef struct {
    int from, start, to;
} Move;
static Game g, history[256];
static int head, depth;
static int rankof(Card card) {
    return card % 13 + 1;
}
static int suit(Card card) {
    return card / 13;
}
static Card top(int c) {
    return g.pile[c][g.count[c] - 1];
}
static void newgame(int suits) {
    memset(&g, 0, sizeof g);
    depth = head = 0;
    g.suits = suits;
    g.rows = 5;
    Card deck[104];
    for (int i = 0; i < 104; i++)
        deck[i] = i % (13 * suits);
    for (int i = 103; i > 0; i--) {
        int j = rand() % (i + 1);
        Card k = deck[i];
        deck[i] = deck[j];
        deck[j] = k;
    }
    for (int i = 0; i < 54; i++)
        g.pile[i % 10][g.count[i % 10]++] = deck[i];
    for (int c = 0; c < 10; c++)
        g.hidden[c] = g.count[c] - 1;
    memcpy(g.stock, deck + 54, 50);
}
static int valid(const Game *p) {
    if ((p->suits != 1 && p->suits != 2 && p->suits != 4) || p->rows > 5 || p->done > 8)
        return 0;
    int seen[52] = {0};
    for (int c = 0; c < 10; c++) {
        if (p->count[c] > 104 || (p->count[c] ? p->hidden[c] >= p->count[c] : p->hidden[c] != 0))
            return 0;
        for (int i = 0; i < p->count[c]; i++) {
            int a = p->pile[c][i];
            if (a >= 13 * p->suits)
                return 0;
            seen[a]++;
        }
    }
    for (int i = 0; i < 10 * p->rows; i++) {
        int a = p->stock[i];
        if (a >= 13 * p->suits)
            return 0;
        seen[a]++;
    }
    int sets = p->done;
    for (int s = 0; s < p->suits; s++) {
        if (seen[13 * s] > 8 / p->suits)
            return 0;
        sets += seen[13 * s];
        for (int i = 1; i < 13; i++)
            if (seen[13 * s + i] != seen[13 * s])
                return 0;
    }
    return sets == 8;
}
static void remember(void) {
    history[head] = g;
    head = (head + 1) % 256;
    if (depth < 256)
        depth++;
    g.moves++;
}
static int undo(void) {
    if (!depth)
        return 0;
    head = (head + 255) % 256;
    g = history[head];
    depth--;
    return 1;
}
static int first(int c) {
    int i = g.count[c] - 1;
    while (i > g.hidden[c] && rankof(g.pile[c][i]) < 13 && g.pile[c][i - 1] == g.pile[c][i] + 1)
        i--;
    return i;
}
static int legal(Move m) {
    int a = m.from, b = m.to, i = m.start;
    return a >= 0 && a < 10 && b >= 0 && b < 10 && a != b && i >= 0 && i < g.count[a] &&
           i >= first(a) && (!g.count[b] || rankof(top(b)) == rankof(g.pile[a][i]) + 1);
}
static void settle(int c) {
    while (g.count[c]) {
        if (g.hidden[c] == g.count[c])
            g.hidden[c]--;
        if (g.count[c] - first(c) < 13)
            break;
        g.count[c] -= 13;
        g.done++;
    }
}
static int play(Move m) {
    if (!legal(m))
        return 0;
    int a = m.from, b = m.to, n = g.count[a] - m.start;
    remember();
    memcpy(g.pile[b] + g.count[b], g.pile[a] + m.start, n);
    g.count[b] += n;
    g.count[a] -= n;
    settle(a);
    settle(b);
    return 1;
}
static int deal(void) {
    if (!g.rows)
        return 0;
    for (int c = 0; c < 10; c++)
        if (!g.count[c])
            return 0;
    remember();
    g.rows--;
    for (int c = 0; c < 10; c++) {
        g.pile[c][g.count[c]++] = g.stock[10 * g.rows + c];
        settle(c);
    }
    return 1;
}
static int hints(Move *options) {
    int n = 0, scores[1300];
    for (int c = 0; c < 10; c++)
        if (g.count[c])
            for (int i = first(c); i < g.count[c]; i++)
                for (int b = 0; b < 10; b++) {
                    Move m = {c, i, b};
                    if (!legal(m) || (!g.count[b] && !i))
                        continue;
                    int score = (i == g.hidden[c] ? 30 : 0) + (i == first(c) ? 10 : 0);
                    if (g.count[b] && suit(top(b)) == suit(g.pile[c][i])) {
                        score += 20;
                        if (g.count[b] - first(b) + g.count[c] - i == 13)
                            score += 100;
                    }
                    int j = n++;
                    while (j && scores[j - 1] < score) {
                        scores[j] = scores[j - 1];
                        options[j] = options[j - 1];
                        j--;
                    }
                    scores[j] = score;
                    options[j] = m;
                }
    return n;
}
