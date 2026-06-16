/*
 * labo.c
 * Test harness that launches both Zombie and Controller as child
 * processes on DEFAULT_HOST, waits for the Controller to finish,
 * then cleans up all remaining processes.
 */

#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>
#include <string.h>
#include <arpa/inet.h>

#include "../libs/utils/utils.h"
#include "../libs/socket/socket_config.h"
#include "./config_labo.h"

/// Function prototypes
void run_zombie(void *arg);
void run_controller(void *arg);
int labo_connect(char *serverIP, int serverPort, int sockfd);
void wait_for_zombie(char *ip, int port);

/// MAIN PROGRAM
/// Launches zombie and controller as child processes, waits for the
/// controller to finish, then sends SIGTERM to the zombie and cleans up.
int main (int argc, char **argv) {
  int port = DEFAULT_PORT;

  if (argc == 2) {
    port = atoi(argv[1]);
  } else if (argc != 1) {
    fprintf(stderr, "Usage: %s [<PORT>]\n", argv[0]);
    return EXIT_FAILURE;
  }

  if (DEBUG) printf("[labo] >> [%d] starts on port %d\n", getpid(), port);
  printf("[labo] Use Ctrl+D to stop everything.\n");

  // Create zombie
  pid_t zombie_pid = fork_and_run1(run_zombie, &port);

  // Wait for the zombie to be ready before launching the controller.
  // wait_for_zombie() polls the zombie by attempting a TCP connection
  // up to NB_ATTEMPTS times with a 1-second delay between each try.
  // This avoids a fixed sleep(1) that may be too short or too long.
  //wait_for_zombie(DEFAULT_HOST, port);
  sleep(1);

  // Create controller
  pid_t controller_pid = fork_and_run1(run_controller, &port);

  // Wait for controller to terminate
  swaitpid(controller_pid, NULL, 0);

  // Cleanup: send SIGTERM to the zombie
  if (DEBUG) printf("[labo] Cleaning up processes...\n");
  skill(zombie_pid, SIGTERM);
  swaitpid(zombie_pid, NULL, 0);

  if (DEBUG) printf("[labo] >> [%d] ends. All processes cleaned up.\n", getpid());
}

/// FUNCTIONS

/**
 * Launches the zombie binary as a child process.
 *
 * PRE: arg: pointer to an int holding the port number.
 * POST: Replaces the current process image with ./bin/zombie via execl.
 */
void run_zombie (void *arg) {
  int port = *(int *)arg;
  char port_str[6];
  sprintf(port_str, "%d", port);
  sexecl(ZOMBIE_PATH, "zombie", port_str, NULL);
}

/**
 * Launches the controller binary as a child process.
 *
 * PRE: arg: pointer to an int holding the port number.
 * POST: Replaces the current process image with ./bin/controller via execl,
 *       targeting DEFAULT_HOST with the given port.
 */
void run_controller (void *arg) {
  int port = *(int *)arg;
  char port_str[6];
  sprintf(port_str, "%d", port);
  sexecl(CONTROLLER_PATH, "controller", DEFAULT_HOST, port_str, NULL);
}

/**
 * Attempts a TCP connection to a server without error-checking.
 *
 * PRE: serverIP: valid IP string. serverPort: valid port number.
 *      sockfd: an open, unconnected socket descriptor.
 * POST: Attempts to connect sockfd to serverIP:serverPort.
 * RES: Returns 0 on success, -1 on failure (does not exit on error).
 */
int labo_connect (char *serverIP, int serverPort, int sockfd) {
  struct sockaddr_in addr;
  memset(&addr, 0, sizeof(addr)); /* en System V */
  addr.sin_family = AF_INET;
  addr.sin_port = htons(serverPort);
  inet_aton(serverIP, &addr.sin_addr);
  int ret = connect(sockfd, (struct sockaddr *)&addr, sizeof(addr));
  return ret;
}

/**
 * Polls the zombie until it is ready to accept connections.
 *
 * PRE: ip: valid IP string. port: valid port number.
 *      The zombie process must be starting up on ip:port.
 * POST: Retries connection up to NB_ATTEMPTS times with a 1-second delay.
 *       Exits with an error message if the zombie never becomes reachable.
 */
void wait_for_zombie (char *ip, int port) {
  printf("[labo] Waiting for zombie to be ready on %s:%d...\n", ip, port);

  int i = 0;
  int sockfd = ssocket();
  int ok = labo_connect(ip, port, sockfd);
  while (i < NB_ATTEMPTS && ok == -1) {
    i++;
    sclose(sockfd);
    sockfd = ssocket();
    ok = labo_connect(ip, port, sockfd);
    sleep(1);
  }

  // Final failure check if not returned by now
  checkCond(ok == -1, "[labo] >> Failed to connect to zombie after multiple attempts. Ensure zombie is running.");
  sclose(sockfd);
}

