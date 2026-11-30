#include <random>
#include <vector>
#include <string>
#include <iostream>
using namespace std;

random_device rd;
mt19937 gen(rd());


int width = 80;
int height = 60;
bool ended = false;
vector<vector<char>> maze;

uniform_int_distribution<> distrib(0, 3);
uniform_int_distribution<> random_x(1, width/2);
uniform_int_distribution<> random_y(1, height/2);

void maze_carver(int y, int x) {
    if (x == width - 2 && y == height - 2) {ended = true; return;}
    bool found_direction = false;
    maze[y][x] = ' ';
    int i = 0;
    while (!found_direction and i < 5) {
        int direction = distrib(gen);
        if (direction == 0 && y > 1 && maze[y-2][x] == '#') {maze[y-1][x] = ' '; maze_carver(y-2, x); found_direction = true;}
        else if (direction == 1 && x > 1 && maze[y][x-2] == '#') {maze[y][x-1] = ' '; maze_carver(y, x-2); found_direction = true;}
        else if (direction == 2 && y < height-2 && maze[y+2][x] == '#') {maze[y+1][x] = ' '; maze_carver(y+2, x); found_direction = true;}
        else if (direction == 3 && x < width-2 && maze[y][x+2] == '#') {maze[y][x+1] = ' '; maze_carver(y, x+2); found_direction = true;}
        i += 1;
    }
}

void generate_maze() {
    if (width%2 == 0) {width += 1;}
    if (height%2 == 0) {height += 1;}
    while (!ended) {
        maze = vector<vector<char>>(height, vector<char>(width, '#'));
        maze_carver(1, 1);
    }
    maze[1][1] = 'S';
    maze[height-2][width-2] = 'E';
    for (int i = 0; i < width*height/2; i++) {
        int y = random_y(gen)*2-1;
        int x = random_x(gen)*2-1;
        if (maze[y][x] == ' ') {
            maze_carver(y, x);
        }
    }
}


int main() {
    generate_maze();
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            cout << maze[y][x];
            cout << ' ';
        }
        cout << "\n";

    }
}

