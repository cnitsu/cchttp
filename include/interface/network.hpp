#ifndef NETWORK_HPP_
#define NETWORK_HPP_

#include "packet.hpp"
#include "request.hpp"
#include "response.hpp"
#include <cstddef>
#include <netinet/in.h>
#include <string>
namespace cchttp {

namespace network {

class Socket {
  friend class HttpServerSocket;

protected:
  int fd_;
  short port_;
  std::string ip_;

public:
  explicit Socket(const int &fd, const struct sockaddr_in &addr);
  explicit Socket(short port, const std::string &ip = "");
  virtual ~Socket();

  void *operator new(size_t);
  void operator delete(void *p) noexcept;

  // disable copy
  Socket(const Socket &) = delete;
  Socket &operator=(const Socket &) = delete;
  // default move
  Socket(Socket &&) = default;
  Socket &operator=(Socket &&) = default;

public:
  bool Bind();
  bool Listen();
  bool Connect();
  Socket *Accept();
  virtual const packet::Packet *Recv(const Socket &remote) const;
  virtual bool Send(const std::string &msg) const;

protected:
  virtual void Close();
};

// TcpSocket
class TcpSocket : public Socket {
public:
  explicit TcpSocket(short port, const std::string &ip = "");
};

// HttpServerSocket
class HttpServerSocket : public TcpSocket {
public:
  explicit HttpServerSocket(short port, const std::string &ip);

public:
  const packet::HttpRequest *Recv(const Socket &remote) const override;
  bool Send(const std::string &msg) const override;
};

// HttpClientSocket
class HttpClientSocket : public TcpSocket {
public:
  explicit HttpClientSocket(short port, const std::string &ip);

public:
  const packet::HttpResponse Recv() const;
};

} // namespace network

} // namespace cchttp

#endif // !NETWORK_HPP_
