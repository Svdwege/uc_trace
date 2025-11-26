// #include "application.hpp"

#include <csignal>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <netinet/in.h>
#include <sys/socket.h>

#include <unistd.h>

using namespace std;
void handler(int signal) {
  std::cout << "Caught signal: " << signal << std::endl;
  exit(signal);
}
int main(int argc, char **argv) {

  struct sigaction sigIntAction{};
  sigIntAction.sa_handler = handler;
  sigemptyset(&sigIntAction.sa_mask);
  sigIntAction.sa_flags = 0;
  sigaction(SIGINT, &sigIntAction, nullptr);

  // creating socket
  int clientSocket = socket(AF_INET, SOCK_STREAM, 0);

  // specifying address
  sockaddr_in serverAddress;
  serverAddress.sin_family = AF_INET;
  serverAddress.sin_port = htons(8081);
  serverAddress.sin_addr.s_addr = INADDR_ANY;

  // sending connection request
  auto v = connect(clientSocket, (struct sockaddr *)&serverAddress,
                   sizeof(serverAddress));
  if (v != 0) {
    cout << "connect failed" << endl;
    return 1;
  }

  // sending data
  uint8_t *bytes = new uint8_t[1024]();
  while (1) {
    auto n = recv(clientSocket, bytes, 1023, 0);
    cout << bytes << endl;
  }
  // closing socket
  close(clientSocket);

  delete[] bytes;

  //  application App;
  //  App.init();
  //  // Main loop
  //  bool done = false;
  //  while (!done) {
  //    done = App.update();
  //  }
  //  App.~application();

  return 0;
}
