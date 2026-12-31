#define _POSIX_C_SOURCE 200809L
#include "tetris.h"

int score_number;
Node *user_rank = NULL;

static void clearRanks(void) {
    while (user_rank) {
        Node *next = user_rank->link;
        free(user_rank);
        user_rank = next;
    }
    score_number = 0;
}

static double recommendationSeconds;
static size_t peakNodes;
static int compareRecommendations(void);

int main(int argc, char **argv){
    if (argc == 2 && !strcmp(argv[1], "--compare")) return compareRecommendations();
	int exit=0;

	srand((unsigned)time(NULL));
    createRankList();

	initscr();
    cbreak();
	noecho();
	keypad(stdscr, TRUE);

	while(!exit){
		clear();
		switch(menu()){
		case MENU_PLAY: play(); break;
		case MENU_RANK: rank(); break;
		case MENU_REC_PLAY: recommendedPlay(); break;
		case MENU_EXIT: exit=1; break;
		default: break;
		}
	}

	endwin();
	clearRanks();
	return 0;
}

static void updateRecommendation(void) {
    RecNode root = {0};
    memcpy(root.recField, field, sizeof(field));
    recommendY = -1;
    struct timespec begin, end;
    clock_gettime(CLOCK_MONOTONIC, &begin);
    modified_recommend(&root);
    clock_gettime(CLOCK_MONOTONIC, &end);
    recommendationSeconds += end.tv_sec - begin.tv_sec + (end.tv_nsec - begin.tv_nsec) / 1e9;
    if (recommendY < 0) gameOver = TRUE;
}

void InitTetris(void) {
    memset(field, 0, sizeof(field));
    for (int i = 0; i < BLOCK_NUM; i++) nextBlock[i] = rand() % NUM_OF_SHAPE;
    score = gameOver = blockRotate = 0;
    blockY = -1;
    blockX = WIDTH / 2 - 2;
    DrawOutline();
    updateRecommendation();
}

void DrawOutline(){

	DrawBox(0,0,HEIGHT,WIDTH);

	move(2,WIDTH+10);
	printw("NEXT BLOCK");
	DrawBox(3,WIDTH+10,4,8);
	DrawBox(9,WIDTH+10,4,8);

	move(15,WIDTH+10);
	printw("SCORE");

	DrawBox(16,WIDTH+10,1,8);
}

int GetCommand(){
	int command;
	command = wgetch(stdscr);
	switch(command){
	case KEY_UP:
		break;
	case KEY_DOWN:
		break;
	case KEY_LEFT:
		break;
	case KEY_RIGHT:
		break;
	case ' ':

		break;
	case 'q':
	case 'Q':
		command = QUIT;
		break;
	default:
		command = NOTHING;
		break;
	}
	return command;
}

int ProcessCommand(int command){
	int ret=1;
	switch(command){
	case QUIT:
		ret = QUIT;
		break;
	case KEY_UP:
		if(CheckToMove(field,nextBlock[0],(blockRotate+1)%4,blockY,blockX))
			blockRotate=(blockRotate+1)%4;
		break;
	case KEY_DOWN:
		if(CheckToMove(field,nextBlock[0],blockRotate,blockY+1,blockX))
			blockY++;
		break;
	case KEY_RIGHT:
		if(CheckToMove(field,nextBlock[0],blockRotate,blockY,blockX+1))
			blockX++;
		break;
	case KEY_LEFT:
		if(CheckToMove(field,nextBlock[0],blockRotate,blockY,blockX-1))
			blockX--;
		break;
	default:
		break;
	}
	return ret;
}

void DrawField(){
	int i,j;
	for(j=0;j<HEIGHT;j++){
		move(j+1,1);
        for (i=0; i<WIDTH; i++) {
			if(field[j][i]==1){
				attron(A_REVERSE);
				printw(" ");
				attroff(A_REVERSE);
			}
			else printw(".");
		}
	}
}

void PrintScore(int score){

	move(17,WIDTH+11);
	printw("%8d",score);
}

void DrawNextBlock(int *nextBlock){
	int i, j;
	for( i = 0; i < 4; i++ ){
		move(4+i,WIDTH+13);
		for( j = 0; j < 4; j++ ){
			if( block[nextBlock[1]][0][i][j] == 1 ){
				attron(A_REVERSE);
				printw(" ");
				attroff(A_REVERSE);
			}
			else printw(" ");
		}
	}

	for( i = 0; i < 4; i++ ){
		move(10+i,WIDTH+13);
		for( j = 0; j < 4; j++ ){
			if( block[nextBlock[2]][0][i][j] == 1 ){
				attron(A_REVERSE);
				printw(" ");
				attroff(A_REVERSE);
			}
			else printw(" ");
		}
	}
}

void DrawBlock(int y, int x, int blockID,int blockRotate,char tile){
	int i,j;
	for(i=0;i<4;i++)
		for(j=0;j<4;j++){
			if(block[blockID][blockRotate][i][j]==1 && i+y>=0){
				move(i+y+1,j+x+1);
				attron(A_REVERSE);
				printw("%c",tile);
				attroff(A_REVERSE);
			}
		}

	move(HEIGHT,WIDTH+10);
}

void DrawBox(int y,int x, int height, int width){
	int i,j;
	move(y,x);
	addch(ACS_ULCORNER);
	for(i=0;i<width;i++)
		addch(ACS_HLINE);
	addch(ACS_URCORNER);
	for(j=0;j<height;j++){
		move(y+j+1,x);
		addch(ACS_VLINE);
		move(y+j+1,x+width+1);
		addch(ACS_VLINE);
	}
	move(y+j+1,x);
	addch(ACS_LLCORNER);
	for(i=0;i<width;i++)
		addch(ACS_HLINE);
	addch(ACS_LRCORNER);
}

char menu(){
	printw("1. play\n");
	printw("2. rank\n");
	printw("3. recommended play\n");
	printw("4. exit\n");
	return wgetch(stdscr);
}

int CheckToMove(char f[HEIGHT][WIDTH],int currentBlock,int blockRotate, int blockY, int blockX){

	for(int i = 0; i < 4; i++){
		for(int j = 0; j < 4; j++){
			int y = i + blockY;
			int x = j + blockX;
			if(block[currentBlock][blockRotate][i][j] == 1){
				if(y >= HEIGHT || x >= WIDTH || x < 0 || y < 0 || f[y][x] == 1){
					return 0;
				}
			}
		}
	}
	return 1;
}

void BlockDown(void) {
    if (CheckToMove(field, nextBlock[0], blockRotate, blockY + 1, blockX)) {
        blockY++;
        return;
    }
    if (blockY < 0 || !CheckToMove(field, nextBlock[0], blockRotate, blockY, blockX)) {
        gameOver = TRUE;
        return;
    }
    int earned = AddBlockToField(field, nextBlock[0], blockRotate, blockY, blockX);
    earned += DeleteLine(field);
    score = score > INT_MAX - earned ? INT_MAX : score + earned;
    for (int i = 1; i < BLOCK_NUM; i++) nextBlock[i - 1] = nextBlock[i];
    nextBlock[BLOCK_NUM - 1] = rand() % NUM_OF_SHAPE;
    blockRotate = 0;
    blockY = -1;
    blockX = WIDTH / 2 - 2;
    updateRecommendation();
}

int AddBlockToField(char f[HEIGHT][WIDTH],int currentBlock,int blockRotate, int blockY, int blockX){

    if (!CheckToMove(f, currentBlock, blockRotate, blockY, blockX)) return 0;
	int touched = 0;
	for(int i = 0; i < 4; i++){
		for(int j = 0; j < 4; j++){
			if(block[currentBlock][blockRotate][i][j] == 1){
				f[blockY+i][blockX+j] = 1;
				if(blockY + i == HEIGHT-1 || f[blockY+i+1][blockX+j] == 1){
					touched++;
				}
			}
		}
	}
	return touched * 10;
}

int DeleteLine(char f[HEIGHT][WIDTH]){

	int line_count = 0;
	for(int i = 0; i < HEIGHT; i++){
		int full = 1;
		for(int j = 0; j < WIDTH; j++){
			if(f[i][j] == 0) {
				full = 0;
				break;
			}
		}
		if(full == 1){
			line_count += 1;
			int i_break = i-1;
			for(int y = i_break; y >= 0; y--){
				for(int x = 0; x < WIDTH; x++){
					f[y+1][x] = f[y][x];
				}
			}
			for(int z = 0; z < WIDTH; z++){
				f[0][z] = 0;
			}
		}
	}
	return line_count * line_count * 100;
}

void DrawShadow(int y, int x, int blockID, int rotation) {
    while (CheckToMove(field, blockID, rotation, y + 1, x)) y++;
    DrawBlock(y, x, blockID, rotation, '/');
}

void DrawBlockWithFeatures(int y, int x, int blockID, int rotation) {
    DrawShadow(y, x, blockID, rotation);
    if (recommendY >= 0) DrawRecommend(recommendY, recommendX, blockID, recommendR);
    DrawBlock(y, x, blockID, rotation, ' ');
}

static int insertRank(const char *name, int points) {
    if (!*name || strlen(name) >= NAMELEN || points < 0) return 0;
    Node *node = malloc(sizeof(*node));
    if (!node) return 0;
    strcpy(node->name, name);
    node->score = points;
    Node **link = &user_rank;
    while (*link && (*link)->score >= points) link = &(*link)->link;
    node->link = *link;
    *link = node;
    score_number++;
    return 1;
}

static int deleteRank(int position) {
    if (position < 1 || position > score_number) return 0;
    Node **link = &user_rank;
    for (int i = 1; i < position; i++) link = &(*link)->link;
    Node *node = *link;
    *link = node->link;
    free(node);
    score_number--;
    return 1;
}

void createRankList(void) {
    FILE *fp = fopen("rank.txt", "r");
    if (!fp) return;
    int n, points;
    char name[NAMELEN];
    clearRanks();
    if (fscanf(fp, "%d", &n) == 1) {
        for (int i = 0; i < n; i++) {
            if (fscanf(fp, "%15s %d", name, &points) != 2 || !insertRank(name, points)) break;
        }
    }
    fclose(fp);
}

void writeRankFile(void) {
    FILE *fp = fopen("rank.txt.tmp", "w");
    if (!fp) { perror("rank.txt.tmp"); return; }
    fprintf(fp, "%d\n", score_number);
    for (Node *n = user_rank; n; n = n->link)
        fprintf(fp, "%s %d\n", n->name, n->score);
    int failed = ferror(fp);
    if (fclose(fp) || failed || rename("rank.txt.tmp", "rank.txt")) {
        perror("rank.txt");
        remove("rank.txt.tmp");
    }
}

void newRank(int points) {
    char name[NAMELEN] = {0};
    clear();
    echo();
    printw("Your name: ");
    int ok = scanw("%15s", name);
    noecho();
    if (ok == 1 && insertRank(name, points)) writeRankFile();
}

void rank(void) {
    clear();
    printw("1. list ranks from X to Y\n2. search by name\n3. delete a rank\n");
    int choice = wgetch(stdscr);
    int first = 1, last = score_number, found = 0;
    char name[NAMELEN] = {0};
    echo();
    if (choice == '3') {
        int pos;
        printw("Rank: ");
        if (scanw("%d", &pos) == 1 && deleteRank(pos)) {
            writeRankFile();
            printw("Rank deleted\n");
            found = 1;
        }
    } else if (choice == '1' || choice == '2') {
        if (choice == '1') {
            printw("X: ");
            if (scanw("%d", &first) != 1) first = 1;
            printw("Y: ");
            if (scanw("%d", &last) != 1) last = score_number;
        } else {
            printw("Name: ");
            if (scanw("%15s", name) != 1) last = 0;
        }
        int i = 1;
        for (Node *n = user_rank; n && i <= last; n = n->link, i++) {
            if (first > 0 && i >= first && (choice == '1' || !strcmp(name, n->name))) {
                printw("%4d %15s %9d\n", i, n->name, n->score);
                found = 1;
            }
        }
    }
    noecho();
    if (!found) printw("No matching rank\n");
    getch();
}

void DrawRecommend(int y, int x, int blockID, int rotation) {
    DrawBlock(y, x, blockID, rotation, 'R');
}

static int bestPlacement(RecNode *root, int weighted) {
    if (!root || root->lv < 0 || root->lv >= BLOCK_NUM) return 0;
    const int rotations[] = {2, 4, 4, 4, 1, 2, 2};
    int id = nextBlock[root->lv], best = -1;
    if (id < 0 || id >= NUM_OF_SHAPE) return 0;
    for (int rot = 0; rot < rotations[id]; rot++) {
        for (int x = 1 - BLOCK_WIDTH; x < WIDTH; x++) {
            if (!CheckToMove(root->recField, id, rot, 0, x)) continue;
            RecNode child = *root;
            child.lv++;
            if ((size_t)child.lv + 1 > peakNodes) peakNodes = (size_t)child.lv + 1;
            int y = 0;
            while (CheckToMove(child.recField, id, rot, y + 1, x)) y++;
            int value = AddBlockToField(child.recField, id, rot, y, x);
            int lines = DeleteLine(child.recField);
            value += weighted ? lines * BLOCK_NUM + y * 40 : lines;
            if (child.lv < BLOCK_NUM) value += bestPlacement(&child, weighted);
            if (value > best || (value == best && !root->lv && y > recommendY)) {
                best = value;
                if (!root->lv) {
                    recommendX = x;
                    recommendY = y;
                    recommendR = rot;
                }
            }
        }
    }
    return best < 0 ? 0 : best;
}

int recommend(RecNode *root) { return bestPlacement(root, 0); }
int modified_recommend(RecNode *root) { return bestPlacement(root, 1); }

// 빈 보드 또는 표준 입력으로 받은 보드에 같은 블록 순서를 적용한다.
static int compareRecommendations(void) {
    RecNode root = {0};
    for (int i = 0; i < BLOCK_NUM; ++i) {
        if (scanf("%d", &nextBlock[i]) != 1 || nextBlock[i] < 0 ||
            nextBlock[i] >= NUM_OF_SHAPE) return 1;
    }
    for (int row = 0; row < HEIGHT; ++row) {
        for (int col = 0; col < WIDTH; ++col) {
            char cell;
            if (scanf(" %c", &cell) != 1 || (cell != '.' && cell != '#')) return 1;
            root.recField[row][col] = cell == '#';
        }
    }
    for (int weighted = 0; weighted <= 1; ++weighted) {
        recommendY = -1;
        int value = weighted ? modified_recommend(&root) : recommend(&root);
        printf("%s ", weighted ? "modified" : "basic");
        if (recommendY < 0) puts("no move");
        else printf("x=%d y=%d rotation=%d value=%d\n", recommendX, recommendY, recommendR, value);
    }
    return 0;
}

static double efficiency(int points, double cost) {
    return cost > 0 ? points / cost : 0;
}

static void showStats(double elapsed) {
    size_t bytes = peakNodes * sizeof(RecNode);
    clear();
    printw("Play: %.3f s   Score: %d\n", elapsed, score);
    printw("Recommendation: %.6f s\n", recommendationSeconds);
    printw("Peak nodes (estimate): %zu bytes\n", bytes);
    printw("Time efficiency: %.3f points/s\n", efficiency(score, recommendationSeconds));
    printw("Space efficiency: %.6f points/byte\n", efficiency(score, bytes));
    printw("Press any key");
    getch();
}

static long long milliseconds(void) {
    struct timespec now;
    clock_gettime(CLOCK_MONOTONIC, &now);
    return now.tv_sec * 1000LL + now.tv_nsec / 1000000;
}

// 입력과 낙하를 같은 루프에서 처리하여 화면과 필드를 동시에 갱신하지 않는다.
static void runGame(int automatic) {
    clear();
    recommendationSeconds = 0;
    peakNodes = 1;
    long long start = milliseconds();
    InitTetris();
    int interval = automatic ? 5 : 1000;
    long long deadline = milliseconds() + interval;
    while (!gameOver) {
        DrawField();
        DrawNextBlock(nextBlock);
        PrintScore(score);
        DrawBlockWithFeatures(blockY, blockX, nextBlock[0], blockRotate);
        refresh();
        long long left = deadline - milliseconds();
        timeout(left > 0 ? (int)left : 0);
        int cmd = GetCommand();
        if (cmd == QUIT) {
            timeout(-1);
            if (automatic) showStats((milliseconds() - start) / 1000.0);
            return;
        }
        if (!automatic) ProcessCommand(cmd);
        if (milliseconds() >= deadline) {
            if (automatic) {
                blockRotate = recommendR;
                blockX = recommendX;
                blockY = recommendY;
            }
            BlockDown();
            deadline = milliseconds() + interval;
        }
    }
    timeout(-1);
    double elapsed = (milliseconds() - start) / 1000.0;
    move(HEIGHT / 2, 1);
    printw("Game Over");
    getch();
    if (automatic) showStats(elapsed);
    newRank(score);
}

void play(void) { runGame(0); }
void recommendedPlay(void) { runGame(1); }
