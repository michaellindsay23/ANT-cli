#include <termios.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>

struct termios original_termios;

void enter_buffer() {
  // swap buffers
  printf("\033[?1049h");
  
  // set background color
  printf("\033[38;5;0m");

  //printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");
  printf("            \n");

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
