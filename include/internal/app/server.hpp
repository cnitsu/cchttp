#ifndef SERVER_HPP_
#define SERVER_HPP_
#include "network/network.hpp"
#include <condition_variable>
#include <mutex>
#include <thread>

namespace cchttp {

namespace server {

class Server {
private:
  cchttp::network::HttpServerSocket *socket_;
  bool is_runing_;
  std::thread runner_;
  std::mutex mtx_;
  std::condition_variable cv_;

public:
  Server(short port = 8080, std::string listen = "");
  virtual ~Server();

  bool Start();
  void Stop();
  void WaitForShutdown();

private:
  void Run();
};

} // namespace server

} // namespace cchttp
#endif // !SERVER_HPP_
