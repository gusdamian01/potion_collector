
#include <stdio.h>
#include <stdbool.h>
#include <ctype.h>

// Configurations
#define MAP_ROWS 12
#define MAP_COLS 12

// Tile codes
#define TILE_WALL 'W'
#define TILE_FLOOR 'F'
#define TILE_POTION 'P'

// Player structure
struct Player
{
    int level;
    int attack;
    int defense; 

    int position_x;
    int position_y;
};


// Globals (Map and Player)
char map [MAP_ROWS][MAP_COLS] = {
    {'W','W','W','W','W','W','W','W','W','W','W','W'},
    {'W','F','F','F','F','F','F','F','F','F','P','W'},
    {'W','F','F','F','F','F','F','F','F','F','F','W'},
    {'W','F','F','F','F','F','F','F','F','F','F','W'},
    {'W','F','F','F','F','F','F','F','F','F','F','W'},
    {'W','F','F','F','F','F','F','F','F','F','F','W'},
    {'W','F','F','F','F','F','F','F','F','F','F','W'},
    {'W','F','F','F','F','F','F','F','F','F','F','W'},
    {'W','F','F','F','F','F','F','F','P','F','F','W'},
    {'W','P','F','F','F','F','F','F','F','F','F','W'},
    {'W','F','F','F','F','F','F','F','F','F','F','W'},
    {'W','W','W','W','W','W','W','W','W','W','W','W'}
};

struct Player player = {1, 5, 5, 3, 3};

// Functions to be implemented
void printMenu(void);
void printMap(void);
void printPlayerStats(void);

char readUserInput(void);
void movePlayer(char dir);
void collectItems(void);

bool isTileWalkable(char t);
int inBounds(int y, int x);

// ====== Main ======
int main(void) {
    while (true) {
    printf("Hello Wizard! 🧙\n");
    printMap();
    printPlayerStats();
    char input = readUserInput();
    if (input == 'Q') {
        printf("Goodbye!\n");
        break;
    }
    movePlayer(input);
    }
    return 0;

}

// Implementations
void printMap(void) {
    for (int x = 0; x < MAP_ROWS; x++) {
        for (int y = 0; y < MAP_COLS; y++) {

            if (x == player.position_x && y == player.position_y) 
                printf("🧙");

            else if (map [x][y] == 'W') 
               printf("🟫");

            else if (map [x][y] == 'F')
               printf("🟩");

            else if (map [x][y] == 'P')
               printf("🧪");
            }
        printf("\n");
    }
}

void printPlayerStats(void) {
    printf("Player Stats:\n");
    printf("Level: %d\n", player.level);
    printf("Attack: %d\n", player.attack);
    printf("Defense: %d\n", player.defense);
    printf("Position: [%d, %d]\n", player.position_x, player.position_y);
}

char readUserInput(void) {
    char c;
    printf("W to move up:\n");
    printf("S to move down:\n");
    printf("A to move left:\n");
    printf("D to move right:\n");
    printf("Q to quit:");
    scanf(" %c", &c);
    return toupper(c);
}

void movePlayer(char dir) {
    int new_x = player.position_x;
    int new_y = player.position_y;

    if (dir == 'W')new_x--;
    else if (dir == 'S')new_x++;
    else if (dir == 'A')new_y--;
    else if (dir == 'D')new_y++;

    if (!inBounds(new_x, new_y)) {
        printf("You hit the edge of the world!\n");
        return;
    }

    if (!isTileWalkable(map[new_x][new_y])) {
        printf("You hit a wall!\n");
        return;
    }

    player.position_x = new_x;
    player.position_y = new_y;
    
    if (map[new_x][new_y] == TILE_POTION) {
        printf("You found a potion! Your stats increase.\n");
        player.attack += 5;
        player.defense += 3;
        player.level ++;
        map[new_x][new_y] = TILE_FLOOR; 
    }

    }
    bool isTileWalkable(char t) {
        return (t == TILE_FLOOR || t == TILE_POTION);
    }

    int inBounds(int y, int x) {
        return (x >= 0 && x < MAP_COLS && y >= 0 && y < MAP_ROWS);
    }