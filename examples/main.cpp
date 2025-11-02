#include "app/server.hpp"

int main(int argc, char *argv[]) {
  cchttp::server::Server *server = new cchttp::server::Server;
  server->Start();
}
