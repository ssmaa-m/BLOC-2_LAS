/*
 * controller.c
 * Client-side bot (controller) that connects to zombie server
 * to send commands and display the interactive shell's output.
 */

#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/socket.h>

#include "./config_controller.h"
#include "../libs/utils/utils.h"
#include "../libs/socket/socket_config.h"
#include "../libs/socket/socket.h"

/// Function prototypes
void handle_user_input(int socket_fd);
void handle_server_response(void *socket_fd_ptr);

/// MAIN PROGRAM
/// Connects to the zombie, forks a child for reading responses, 
/// and uses the parent process for sending input commands.
int main (int argc, char **argv) {
  char *host = DEFAULT_HOST;
  int port = DEFAULT_PORT;

  if (argc == 3) {
    host = argv[1];
    port = atoi(argv[2]);
  } else if (argc != 1) {
    fprintf(stderr, "Usage: %s [<IP> <PORT>]\n", argv[0]);
    return EXIT_FAILURE;
  }

  if (DEBUG) {
    printf("[controller] >> [%d] starts for %s:%d\n", getpid(), host, port);
    fflush(stdout);
  }

  // Open a single TCP connection to the zombie
  int socket_fd = initSocketClient(host, port);

  // Spawn a child process to handle server responses (read from socket)
  // This allows parallel reading from the server and user input
  pid_t reader_pid = fork_and_run1(handle_server_response, &socket_fd);

  // PARENT PROCESS 
  // Handle user input (send to socket)
  handle_user_input(socket_fd);

  // Once input is done (EOF), close the write-half of the socket.
  // This sends an EOF to the zombie's shell, causing it to terminate.
  checkNeg(shutdown(socket_fd, SHUT_WR), "[controller] >> shutdown error");
  sclose(socket_fd);

  // Wait for the reader child to finish 
  // (when the socket is closed by zombie shell)
  swaitpid(reader_pid, NULL, 0);

  if (DEBUG) printf("[controller] >> [%d] ends\n", getpid());
}

/// FUNCTIONS

/**
 * Reads a command from standard input and sends it to the zombie.
 * 
 * PRE: socket_fd: a valid, connected TCP socket descriptor.
 * POST: Reads lines from stdin until EOF (Ctrl+D) and writes them to the socket.
 */
void handle_user_input (int socket_fd) {
  char cmd[S_CMD_BUFFER_SIZE];

  printf("[controller] Ready to send commands. Type your bash commands below (Ctrl+D to exit).\n");

  // Read from standard input until EOF
  ssize_t cmd_size;
  while ((cmd_size = sread(0, cmd, S_CMD_BUFFER_SIZE)) > 0) {
    nwrite(socket_fd, cmd, cmd_size);
  }
}

/**
 * Reads the response from the zombie through the socket and prints it to stdout.
 * 
 * PRE: socket_fd_ptr: pointer to the connected TCP socket file descriptor.
 * POST: Continuously reads data from the socket and prints it to stdout 
 *       until the connection is closed by the remote peer (read returns 0).
 */
void handle_server_response (void *socket_fd_ptr) {
  int socket_fd = *((int *)socket_fd_ptr);
  ssize_t nbr_byte_received = 0;
  char cmd_result[R_CMD_RES_BUFFER_SIZE];

  // Read from socket and print to stdout until connection is closed
  while ((nbr_byte_received = sread(socket_fd, cmd_result, R_CMD_RES_BUFFER_SIZE - 1)) > 0) {
    cmd_result[nbr_byte_received] = '\0';
    printf("%s", cmd_result);
    fflush(stdout); // ensure output is displayed immediately
  }
  
  sclose(socket_fd);
}
