#include "cchttp.hpp"
#include "app/client.hpp"
#include "app/server.hpp"
#include "logger/logger.hpp"
#include "pool/thread.hpp"
#include "request.hpp"
#include "response.hpp"

#include <chrono>
#include <csignal>
#include <thread>

using cchttp::log::Logger;
using cchttp::pool::ThreadPool;
using cchttp::server::Server;

void cchttp::server::run(short port) {
  static Logger &logger = Logger::GetLogger();
  static Server *server = new Server(port);

  std::signal(SIGINT, [](int) {
    server->Stop();
    logger.Debug("[ccHttp] Collecting ThreadPool and Server...");
  });

  bool ret = server->Start();
  if (!ret) {
    throw;
  }
  logger.Info("[ccHttp] Server listening on port: {}.", port);

  server->WaitForShutdown();

  std::this_thread::sleep_for(std::chrono::seconds(5));
  ThreadPool::Release();
  if (server) {
    delete server;
  }
  logger.Info("[ccHttp] Server is terminated.");
}

using cchttp::network::packet::HttpRequest;
using cchttp::network::packet::HttpResponse;
using cchttp::network::packet::RequestMethod;
const HttpResponse cchttp::client::fetch(RequestMethod method,
                                         const std::string &url) {
  const HttpRequest req(method, url);
  Client client = Client(url);
  const HttpResponse &res = client.Fetch(req);
  return res;
}
