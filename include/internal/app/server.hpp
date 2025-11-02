#ifndef SERVER_HPP_
#define SERVER_HPP_
#include "network/network.hpp"

namespace cchttp {

namespace server {

class Server {
private:
  Socket *socket_;

public:
  Server(short port = 8080, std::string listen = "");
  virtual ~Server();

  bool Start();
};

} // namespace server

} // namespace cchttp
#endif // !SERVER_HPP_
