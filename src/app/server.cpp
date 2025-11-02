#include "app/server.hpp"
#include "network/network.hpp"

#include <cstdio>

using namespace cchttp::server;

Server::Server(short port, std::string listen) {
  socket_ = new TcpSocket(port, listen);
}
Server::~Server() { delete socket_; }

bool Server::Start() {
  if (socket_ == nullptr) {
    perror("[ccHttp] boot failure!");
  }
  bool ret = socket_->Bind() && socket_->Listen();
  if (ret) {
    while (1) {
      auto client = socket_->Accept();
      client.Send("<h1>Hello ccHttp</h1>");
    }
  }
  return ret;
}
