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

void cchttp::server::run() {
  static Logger &logger = Logger::GetLogger();
  static Server *server = new Server();

  std::signal(SIGINT, [](int) {
    server->Stop();
    logger.Debug("[ccHttp] Collecting ThreadPool and Server...");
  });

  bool ret = server->Start();
  if (!ret) {
    throw;
  }
  logger.Info("[ccHttp] Server listening on default port: 8080.");

  server->WaitForShutdown();

  std::this_thread::sleep_for(std::chrono::seconds(5));
  ThreadPool::Release();
  if (server) {
    delete server;
    logger.Info("[ccHttp] Server is terminated.");
  }
}
