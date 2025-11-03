#include "network.hpp"
#include "logger/logger.hpp"
#include "packet.hpp"
#include "pool/memory.hpp"
#include "request.hpp"
#include "response.hpp"

#include <arpa/inet.h>
#include <cstdlib>
#include <netinet/in.h>
#include <string>
#include <sys/socket.h>
#include <unistd.h>

using cchttp::log::Logger;
using cchttp::network::HttpClientSocket;
using cchttp::network::HttpServerSocket;
using cchttp::network::Socket;
using cchttp::network::TcpSocket;
using cchttp::network::packet::HttpRequest;
using cchttp::network::packet::HttpResponse;
using cchttp::network::packet::Packet;
using cchttp::pool::FixedSizePool;

Logger &logger = Logger::GetLogger();
FixedSizePool socket_pool(sizeof(Socket), 1024);

Socket::Socket(const int &fd, const struct sockaddr_in &addr) : fd_(fd) {
  ip_ = ntohs(addr.sin_addr.s_addr);
  port_ = ntohs(addr.sin_port);
}

Socket::Socket(short port, const std::string &ip)
    : port_(port), ip_(ip), fd_(-1) {};

Socket::~Socket() {
  if (fd_ != -1) {
    Close();
  }
}

void *Socket::operator new(size_t) {
  logger.Debug("[Socket] Creating a new Socket...");
  return socket_pool.Allocate();
}

void Socket::operator delete(void *p) noexcept {
  logger.Debug("[Socket] Collecting a Socket...");
  socket_pool.Dealoocate(p);
};

bool Socket::Bind() {
  if (fd_ < 0) {
    logger.Error("[Socket] invaild fd!");
    return false;
  }
  struct sockaddr_in addr;
  addr.sin_family = AF_INET;
  if (ip_.empty()) {
    addr.sin_addr.s_addr = INADDR_ANY;
  } else {
    addr.sin_addr.s_addr = inet_addr(ip_.c_str());
  }
  addr.sin_port = htons(port_);
  int ret = bind(fd_, (struct sockaddr *)&addr, sizeof(addr));
  if (ret < 0) {
    logger.Error("[Socket] invaild bind!");
    return false;
  }
  return true;
}

bool Socket::Listen() {
  if (fd_ < 0) {
    logger.Error("[Socket] invaild fd!");
    return false;
  }
  int ret = listen(fd_, 1024);
  if (ret < 0) {
    logger.Error("[Socket] invaild listen!");
    return false;
  }
  return true;
}

bool Socket::Connect() {
  struct sockaddr_in server_addr;
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = inet_addr(ip_.c_str());
  server_addr.sin_port = htons(port_);
  int ret = connect(fd_, (struct sockaddr *)&server_addr, sizeof(server_addr));
  if (ret == -1) {
    logger.Error("[Socket] invaild connnect!");
  }
  return true;
}

Socket *Socket::Accept() {
  struct sockaddr_in client_addr;
  socklen_t client_addr_len = sizeof(client_addr);
  int client = accept(fd_, (struct sockaddr *)&client_addr, &client_addr_len);
  if (client == -1) {
    logger.Error("[Socket] invaild accept!");
    return new Socket(-1, client_addr);
  }
  return new Socket(client, client_addr);
}

const Packet *Socket::Recv(const Socket &remote) const {
  char buf[1024];
  int ret = recv(remote.fd_, buf, 1024, 0);
  if (ret == -1) {
    logger.Error("[Socket] invaild recv!");
    return nullptr;
  }
  return new Packet;
}

bool Socket::Send(const std::string &msg) const {
  int ret = send(fd_, msg.c_str(), msg.length(), 0);
  if (ret == -1) {
    logger.Error("[Socket] invaild send!");
    return false;
  }
  return true;
}

void Socket::Close() {
  close(fd_);
  fd_ = -1;
}

// TcpSocket
TcpSocket::TcpSocket(short port, const std::string &ip) : Socket(port, ip) {
  fd_ = socket(AF_INET, SOCK_STREAM, 0);
  log::Logger::GetLogger().Debug("[Socket] initial Socket ip: {} port: {}", ip,
                                 port);
}

// HttpServerSocket
HttpServerSocket::HttpServerSocket(short port, const std::string &ip)
    : TcpSocket(port, ip) {}

const HttpRequest *HttpServerSocket::Recv(const Socket &remote) const {
  char *buf;
  buf = (char *)std::malloc(1024);
  int ret = recv(remote.fd_, buf, 1024, 0);
  if (ret == -1) {
    logger.Error("[Socket] invaild recv!");
    return nullptr;
  }
  std::string buffer(buf, buf + ret);
  return new HttpRequest(buf);
}

bool HttpServerSocket::Send(const std::string &msg) const {
  return Socket::Send(msg);
}

HttpClientSocket::HttpClientSocket(short port, const std::string &ip)
    : TcpSocket(port, ip) {}

const HttpResponse HttpClientSocket::Recv() const {

  // Receive HTTP response
  char *buf;
  buf = (char *)std::malloc(1024);
  int ret = recv(fd_, buf, 1024, 0);
  if (ret == -1) {
    log::Logger::GetLogger().Error("[cchttp::client] recv error!");
    return HttpResponse("500 Internal Server Error");
  }

  std::string response_buffer(buf, buf + ret);
  std::free(buf);
  return HttpResponse(response_buffer);
}
