#ifndef CLIENT_HPP_
#define CLIENT_HPP_

#include "network.hpp"
#include "request.hpp"
#include "response.hpp"
#include <string>
namespace cchttp {

namespace client {

class Client {
public:
  explicit Client(const short port, const std::string &ip);
  explicit Client(const std::string &url);
  virtual ~Client();

  // void *operator new(std::size_t);
  // void operator delete(void *p) noexcept;

public:
  const network::packet::HttpResponse
  Fetch(const network::packet::HttpRequest &request);

private:
  network::HttpClientSocket *socket_;
};

} // namespace client

} // namespace cchttp

#endif // !CLIENT_HPP_
