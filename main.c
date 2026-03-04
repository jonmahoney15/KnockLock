#include <stdio.h>
#include <stdbool.h>
#include <unistd.h>
#include <poll.h>
#include <termios.h>

bool listener(int timeout_ms);

int main() {

  int password_knocks_ms_between[] = {5000, 5000, 5000};
  int length = sizeof(password_knocks_ms_between) / sizeof(password_knocks_ms_between[0]);

  printf("Knocklock started!\n");

  bool shouldUnlock = false;

  bool firstKnock = listener(0);

  if (firstKnock) {
    printf("First Knock\n");

    int validknocks = 1; 
    for(int i = 0; i < length; i++) {
      int ms_before_next_knock = password_knocks_ms_between[i];
      bool missedKnock = true;
      for(int millisec = 1; millisec < password_knocks_ms_between[i] + 500; millisec++) {

        bool knock = listener(1);

        if (millisec % 1000 == 0) {
          printf("1 second has passed\n");
        }

        if (knock) {
          if (millisec >= ms_before_next_knock-500 && millisec <= ms_before_next_knock+500) {
            printf("Valid Knock\n");
            missedKnock = false;
            validknocks++;
 
            if (validknocks == length+1) {
              shouldUnlock = true;
            }
          } else {
            shouldUnlock = false;
            break;
          }
        }

      }

      if (missedKnock) {
        printf("Missed a knock\n");
        shouldUnlock = false;
        break;
      }
    }
  }

  if (shouldUnlock) {
    printf("UNLOCKED!\n");
  } else {
    printf("LOCKED!\n");
  }

  return 0;
}

// Function waits for spacebar press within timeout_ms milliseconds
// If timeout_ms = 0 → wait indefinitely
bool listener(int timeout_ms) {
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);      // Save current terminal settings
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);    // Disable canonical mode & echo
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

    struct pollfd pfd;
    pfd.fd = STDIN_FILENO;
    pfd.events = POLLIN;

    bool result = false;
    int wait_time = (timeout_ms == 0) ? -1 : timeout_ms; // -1 means wait forever
    int ret = poll(&pfd, 1, wait_time);

    if (ret > 0) {
        char c;
        read(STDIN_FILENO, &c, 1);
        if (c == ' ') result = true;     // Spacebar pressed
    }

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt); // Restore terminal settings
    return result;
}
