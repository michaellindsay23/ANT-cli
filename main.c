#include <termios.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>

struct termios original_termios;

// TODO: Board state
int board_width;
int board_height;

// TODO: Ant state
int ant_position = 0;

// TODO: Threading for input? -> hold board process until input has been handled

void enter_buffer() {
  // swap buffers
  printf("\033[?1049h");

  // change screen width
  printf("\033[=40h");

  // set background color, clear background, return cursor to home
  printf("\033[48;2;0;0;0m\033[2J\033[H");

  // set foreground (text) color to white
  printf("\033[38;2;255;255;255m");

  // MOVE LATER set specific tile to white, the space is what colors the tile
  printf("\033[10;100H\033[48;2;255;255;255m ");

  // reset background color, return cursor to home
  printf("\033[48;2;0;0;0m\033[H");

  fflush(stdout);
}

void disable_term_raw_mode() {
  tcsetattr(STDIN_FILENO, TCSAFLUSH, &original_termios);
}

void enable_term_raw_mode() {
  // Save original terminal attributes
  tcgetattr(STDIN_FILENO, &original_termios);

  // Restore original terminal attributes when exiting
  atexit(disable_term_raw_mode);

  // Create new terminal environment
  struct termios raw = original_termios;

  // Edit current terminal into raw mode
  // Not quite equivalent to disabling the flags as below, idk the difference atp
  cfmakeraw(&raw);

  /*
  // Disable canonical mode and local echo
  raw.c_cflag &= ~(ECHO | ICANON);

  // Disable control keys interfering with the terminal
  raw.c_iflag &= ~(BRKINT | ICRNL | INPCK | ISTRIP | IXON);
  raw.c_oflag &= ~(OPOST);
  raw.c_cflag |= (CS8);
  raw.c_lflag &= ~(IEXTEN);
  */

  // Return from read() when 1 byte is available, no timeout
  raw.c_cc[VMIN] = 1;
  raw.c_cc[VTIME] = 0;

  // Apply configurations, flush buffer
  tcsetattr(STDERR_FILENO, TCSAFLUSH, &raw);
}

int main() {
  enable_term_raw_mode();

  enter_buffer();

  printf("'q' to quit: ");
  fflush(stdout);

  // Listen for a character input
  char c;
  while (read(STDIN_FILENO, &c, 1) == 1 && c != 'q') {}

  // exit buffer, returning to original environment
  printf("\033[?1049l");
  fflush(stdout);

  return 0;
}
