#include "game.h"
#include <stdio.h>
#include <assert.h>
int main(void) {
    Move opts[1300];
    int actions = 0;
    for (int suits = 1; suits <= 4; suits *= 2)
        for (int round = 0; round < 100; round++) {
            newgame(suits);
            assert(valid(&g));
            for (int i = 0; i < 500; i++) {
                int n = hints(opts);
                Game before = g;
                int k = n ? rand() % (n < 5 ? n : 5) : 0;
                int use_deal = !n || (g.rows && !(rand() % 12));
                if (use_deal && !deal()) {
                    if (!n)
                        break;
                    use_deal = 0;
                }
                if (!use_deal)
                    assert(play(opts[k]));
                assert(valid(&g));
                Game after = g;
                assert(undo() && !memcmp(&before, &g, sizeof g));
                assert(use_deal ? deal() : play(opts[k]));
                assert(!memcmp(&after, &g, sizeof g));
                actions++;
            }
            while (undo())
                assert(valid(&g));
        }
    memset(&g, 0, sizeof g);
    g.suits = 1;
    g.done = 7;
    for (int i = 12; i > 0; i--)
        g.pile[0][g.count[0]++] = i;
    g.count[1] = 1;
    g.pile[1][0] = 0;
    assert(valid(&g) && play((Move){1, 0, 0}) && g.done == 8 && valid(&g));
    assert(undo() && g.done == 7);
    g.rows = 1;
    assert(!deal());
    g.pile[0][0] = 13;
    g.pile[0][1] = 12;
    g.count[0] = 2;
    assert(first(0) == 1);
    printf("%d moves and undo, 300 games, completion & edge cases OK\n", actions);
}
