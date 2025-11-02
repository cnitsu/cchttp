#include "cchttp.hpp"
#include "app/server.hpp"
#include "pool/thread.hpp"
#include <chrono>
#include <csignal>
#include <iostream>
#include <thread>

using cchttp::pool::ThreadPool;
using cchttp::server::Server;

void cchttp::server::run() {
  static Server *server = new Server();

  std::signal(SIGINT, [](int) {
    server->Stop();
    std::cout << "[ccHttp] Collecting ThreadPool and Server...\n";
  });

  bool ret = server->Start();
  if (!ret) {
    throw;
  }
  std::cout << "[ccHttp] Server listening on default port: 8080.\n";

  server->WaitForShutdown();

  std::this_thread::sleep_for(std::chrono::seconds(5));
  ThreadPool::Release();
  if (server) {
    delete server;
    std::cout << "[ccHttp] Server is terminated.\n";
  }
}
