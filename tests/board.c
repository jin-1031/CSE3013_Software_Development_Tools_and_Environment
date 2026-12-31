#define main game_main
#include "../Project2_Tetris/tetris.c"
#undef main
#include <assert.h>

int main(void) {
    memset(field[HEIGHT-1], 1, WIDTH);
    memset(field[HEIGHT-2], 1, WIDTH);
    assert(DeleteLine(field) == 400);
    assert(!CheckToMove(field, 0, 0, 0, -1));
    assert(!AddBlockToField(field, 0, 0, -2, 0));
    for (int i = 0; i < NUM_OF_SHAPE; i++) {
        nextBlock[0] = i;
        updateRecommendation();
        assert(!gameOver && recommendY >= 0);
        assert(CheckToMove(field, i, recommendR, recommendY, recommendX));
        assert(!CheckToMove(field, i, recommendR, recommendY+1, recommendX));
    }
    RecNode root = {0};
    for (int i = 0; i < BLOCK_NUM; ++i) nextBlock[i] = 0;
    assert(recommend(&root) > 0);
    assert(CheckToMove(field, 0, recommendR, recommendY, recommendX));
    assert(modified_recommend(&root) > 0 && peakNodes == BLOCK_NUM+1);
    assert(!memcmp(root.recField, field, sizeof(field)));
    root.lv = BLOCK_NUM;
    assert(!recommend(&root) && !modified_recommend(&root));
    assert(efficiency(10, 0) == 0 && efficiency(10, 2) == 5);
    memset(field, 1, sizeof(field));
    blockY = -1;
    BlockDown();
    assert(gameOver && score == 0);
    createRankList();
    assert(score_number == 0);
    assert(insertRank("a", 20) && insertRank("b", 40) && insertRank("c", 20));
    assert(!insertRank("abcdefghijklmnop", 0));
    assert(!deleteRank(4) && !deleteRank(0));
    assert(!strcmp(user_rank->name, "b"));
    assert(deleteRank(1) && !strcmp(user_rank->name, "a"));
    writeRankFile();
    clearRanks();
    createRankList();
    assert(score_number == 2 && !strcmp(user_rank->link->name, "c"));
    assert(deleteRank(2) && deleteRank(1) && !user_rank);
    clearRanks();
}
