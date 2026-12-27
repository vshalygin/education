#include <iostream>
#include <vector>
#include <chrono>
#include <thread>

using game_field = std::vector<std::vector<char>>;

game_field create_game_field(unsigned rows, unsigned colomns)
{
    return std::vector<std::vector<char>>(rows, std::vector<char>(colomns, ' '));
}

void print_game_field(const game_field &game_field)
{
    for(size_t i = 0; i < game_field.size(); ++i) {
        for(size_t j = 0; j < game_field[i].size(); ++j) {
            std::cout << game_field[i][j];
        }
        std::cout << std::endl;
    }
}

bool is_alive(char ch)
{
    return ch == '*';
}

void set_alive(char &ch)
{
    ch = '*';
}

void set_dead(char &ch)
{
    ch = ' ';
}

unsigned count_neighbors(const game_field &curr_field, size_t x, size_t y)
{
    unsigned ans = 0;
    ans += (x != 0 && y != 0 && is_alive(curr_field[x - 1][y - 1]));
    ans += (x != 0 && is_alive(curr_field[x-1][y]));
    ans += (x != 0 && y != (curr_field[x].size()-1) && is_alive(curr_field[x-1][y + 1]));
    ans += (y != 0 && is_alive(curr_field[x][y-1]));
    ans += (y != (curr_field[x].size() - 1) && is_alive(curr_field[x][y + 1]));
    ans += (x != (curr_field.size() - 1) && y != 0 && is_alive(curr_field[x + 1][y - 1]));
    ans += (x != (curr_field.size() - 1) && is_alive(curr_field[x + 1][y]));
    ans += (x != (curr_field.size() - 1) && y != (curr_field[x].size() - 1) &&
            is_alive(curr_field[x + 1][y + 1]));

    return ans;
}

void make_game_move(const game_field &curr_field, game_field &next_field)
{
    for(size_t i = 0; i < curr_field.size(); ++i) {
        for(size_t j = 0; j < curr_field[i].size(); ++j) {
            const auto neighbors = count_neighbors(curr_field, i, j);
            if(is_alive(curr_field[i][j]) && (neighbors < 2 || neighbors > 3)) {
                set_dead(next_field[i][j]);
            } else if(neighbors == 3) {
                set_alive(next_field[i][j]);
            }
        }
    }
}

unsigned count_alive_cells(const game_field &curr_field)
{
    unsigned ans = 0;
    for(size_t i = 0; i < curr_field.size(); ++i) {
        for(size_t j = 0; j < curr_field[i].size(); ++j) {
            ans += is_alive(curr_field[i][j]);
        }
    }
    return ans;
}

bool is_fields_equal(const game_field &lhs, const game_field &rhs)
{
    for(size_t i = 0; i < lhs.size(); ++i) {
        for(size_t j = 0; j < lhs[i].size(); ++j) {
            if(lhs[i][j] != rhs[i][j]) return false;
        }
    }
    return true;
}

void copy_field(const game_field &source, game_field &target)
{
    for(size_t i = 0; i < source.size(); ++i) {
        for(size_t j = 0; j < source[i].size(); ++j) {
            target[i][j] = source[i][j];
        }
    }
}

void run_game()
{
    auto curr_field = create_game_field(50, 50);
    auto prev_field = curr_field;
    set_alive(curr_field[25][25]);
    set_alive(curr_field[26][25]);
    set_alive(curr_field[24][26]);
    set_alive(curr_field[25][26]);
    set_alive(curr_field[26][27]);

    do {
        system("cls");
        print_game_field(curr_field);

        copy_field(curr_field, prev_field);

        make_game_move(prev_field, curr_field);

        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    } while(count_alive_cells(curr_field) && !is_fields_equal(curr_field, prev_field));
}

int main()
{
    run_game();
    return 0;
}
