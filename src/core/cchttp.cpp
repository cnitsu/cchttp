#include "cchttp.hpp"
#include "app/server.hpp"
#include "logger/logger.hpp"
#include "pool/thread.hpp"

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
