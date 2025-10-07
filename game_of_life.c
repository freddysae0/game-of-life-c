#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <sys/ioctl.h>
#include <signal.h>

// ANSI color codes
#define COLOR_RESET "\033[0m"
#define COLOR_CYAN "\033[96m"     // Newborn (1-2 generations)
#define COLOR_GREEN "\033[92m"    // Young (3-5 generations)
#define COLOR_YELLOW "\033[93m"   // Mature (6-10 generations)
#define COLOR_MAGENTA "\033[95m"  // Old (11-20 generations)
#define COLOR_RED "\033[91m"      // Ancient (20+ generations)

// Global variables for terminal size
int WIDTH;
int HEIGHT;

// Global variables for cleanup
int **global_board = NULL;
int **global_age = NULL;
int running = 1;

void get_terminal_size(int *width, int *height) {
    struct winsize w;
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
    
    // Each cell takes 2 characters ("■ "), so divide by 2
    *width = w.ws_col / 2;
    *height = w.ws_row - 1; // Leave one line for potential overflow
    
    // Set minimum sizes
    if (*width < 10) *width = 10;
    if (*height < 10) *height = 10;
}

void initialize_board(int **board, int **age) {
    srand(time(0));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = rand() % 2;
            age[i][j] = board[i][j] ? 1 : 0;
        }
    }
}

const char* get_color_for_age(int age) {
    if (age == 0) return COLOR_RESET;
    if (age <= 2) return COLOR_CYAN;
    if (age <= 5) return COLOR_GREEN;
    if (age <= 10) return COLOR_YELLOW;
    if (age <= 20) return COLOR_MAGENTA;
    return COLOR_RED;
}

void print_board(int **board, int **age) {
    printf("\033[2J\033[H"); // Clear screen and move cursor to home position
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (board[i][j]) {
                printf("%s■ %s", get_color_for_age(age[i][j]), COLOR_RESET);
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
    fflush(stdout);
}

int count_neighbors(int **board, int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue;
            
            int nx = (x + i + HEIGHT) % HEIGHT;
            int ny = (y + j + WIDTH) % WIDTH;
            
            count += board[nx][ny];
        }
    }
    return count;
}

void update_board(int **board, int **age) {
    // Allocate temporary arrays
    int **new_board = malloc(HEIGHT * sizeof(int*));
    int **new_age = malloc(HEIGHT * sizeof(int*));
    for (int i = 0; i < HEIGHT; i++) {
        new_board[i] = calloc(WIDTH, sizeof(int));
        new_age[i] = calloc(WIDTH, sizeof(int));
    }
    
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = count_neighbors(board, i, j);
            
            if (board[i][j]) {
                // Cell is alive
                if (neighbors == 2 || neighbors == 3) {
                    new_board[i][j] = 1;
                    new_age[i][j] = age[i][j] + 1; // Increment age
                }
            } else {
                // Cell is dead
                if (neighbors == 3) {
                    new_board[i][j] = 1;
                    new_age[i][j] = 1; // Newborn cell
                }
            }
        }
    }
    
    // Copy new board and age to old arrays
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = new_board[i][j];
            age[i][j] = new_age[i][j];
        }
    }
    
    // Free temporary arrays
    for (int i = 0; i < HEIGHT; i++) {
        free(new_board[i]);
        free(new_age[i]);
    }
    free(new_board);
    free(new_age);
}


void cleanup_and_exit() {
    printf("\033[2J\033[H"); // Clear screen
    printf("\nCleaning up and exiting...\n");
    
    if (global_board != NULL && global_age != NULL) {
        for (int i = 0; i < HEIGHT; i++) {
            free(global_board[i]);
            free(global_age[i]);
        }
        free(global_board);
        free(global_age);
    }
    
    printf("Memory freed. Goodbye!\n");
    exit(0);
}

void signal_handler(int signum) {
    if (signum == SIGINT) {
        cleanup_and_exit();
    }
}

void main_game_loop(int **board, int **age){
    while (running) {
        print_board(board, age);
        update_board(board, age);
        usleep(200000); // 200ms 
    }
}

int main() {
    // Set up signal handler for Ctrl+C
    signal(SIGINT, signal_handler);
    
    get_terminal_size(&WIDTH, &HEIGHT);
    
    printf("Terminal size: %dx%d\n", WIDTH, HEIGHT);
    printf("Starting Game of Life...\n");
    printf("Press Ctrl+C to exit\n");
    sleep(1);
    
    // Allocate dynamic arrays
    global_board = malloc(HEIGHT * sizeof(int*));
    global_age = malloc(HEIGHT * sizeof(int*));
    for (int i = 0; i < HEIGHT; i++) {
        global_board[i] = calloc(WIDTH, sizeof(int));
        global_age[i] = calloc(WIDTH, sizeof(int));
    }
    
    initialize_board(global_board, global_age);
    
    // Clear screen
    printf("\033[2J");
    
    main_game_loop(global_board, global_age);
    
    // This is reached only when  'running'  becomes 0
    cleanup_and_exit();
    
    return 0;
}
