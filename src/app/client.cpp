#include "app/client.hpp"
#include "logger/logger.hpp"
#include "network.hpp"
#include "request.hpp"
#include "response.hpp"

#include <arpa/inet.h>
#include <cstring>
#include <netdb.h>
#include <string>

using cchttp::client::Client;
using cchttp::network::packet::HttpRequest;
using cchttp::network::packet::HttpResponse;

Client::Client(const short port, const std::string &ip) {
  socket_ = new network::HttpClientSocket(port, ip);
  bool ret = socket_->Connect();
  if (!ret) {
    log::Logger::GetLogger().Warn("[cchttp::client] initial failure!");
  }
}

Client::Client(const std::string &url) {
  struct http_url {
    std::string host;
    int port;
    std::string path;
  };

  http_url parsed;
  size_t host_start = 0;
  size_t scheme_end = url.find("://");
  if (scheme_end != std::string::npos) {
    host_start = scheme_end + 3;
  } else {
    host_start = 0;
  }

  size_t path_start = url.find('/', host_start);
  if (path_start == std::string::npos) {
    parsed.host = url.substr(host_start);
    parsed.path = "/";
  } else {
    parsed.host = url.substr(host_start, path_start - host_start);
    parsed.path = url.substr(path_start);
  }

  size_t port_start = parsed.host.find(':');
  if (port_start != std::string::npos) {
    parsed.port = std::stoi(parsed.host.substr(port_start + 1));
    parsed.host = parsed.host.substr(0, port_start);
  } else {
    parsed.port = 80;
  }

  struct hostent *server = gethostbyname(parsed.host.c_str());
  if (server == nullptr) {
    return;
  }

  struct in_addr addr;
  memcpy(&addr, server->h_addr, sizeof(struct in_addr));
  std::string ip_str = inet_ntoa(addr);
  socket_ = new network::HttpClientSocket(parsed.port, ip_str);
  bool ret = socket_->Connect();
  if (!ret) {
    log::Logger::GetLogger().Warn("[cchttp::client] initial failure!");
  }
}

Client::~Client() { delete socket_; }

const HttpResponse Client::Fetch(const HttpRequest &request) {
  socket_->Send(request.ToString());

  return socket_->Recv();
}
