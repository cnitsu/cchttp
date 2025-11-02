#ifndef SERVER_HPP_
#define SERVER_HPP_
#include <string>

class Server {
private:
  short port_;
  std::string listen_;

public:
  Server(short port = 8080, std::string listen = "0.0.0.0");
  virtual ~Server();

  bool Start();
};

#endif // !SERVER_HPP_
