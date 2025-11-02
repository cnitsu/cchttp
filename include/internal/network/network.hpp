#ifndef NETWORK_HPP_
#define NETWORK_HPP_

#include <netinet/in.h>
#include <string>
class Socket {
protected:
  int fd_;
  short port_;
  std::string ip_;
  std::string buffer_;

public:
  explicit Socket(const int &fd, const struct sockaddr_in &addr);
  explicit Socket(short port, std::string ip = "");
  virtual ~Socket();

  virtual bool Bind();
  virtual bool Listen();
  virtual bool Connect();
  virtual Socket Accept();
  virtual bool Recv();
  virtual bool Send(const std::string &msg);

protected:
  virtual void Close();
};

// TcpSocket
class TcpSocket : public Socket {
public:
  explicit TcpSocket(short port, std::string ip = "");

protected:
};

#endif // !NETWORK_HPP_
