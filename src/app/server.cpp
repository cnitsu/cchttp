#include "app/server.hpp"
#include "logger/logger.hpp"
#include "pool/thread.hpp"
#include "router.hpp"

#include <mutex>

using cchttp::log::Logger;
using cchttp::network::HttpServerSocket;
using cchttp::pool::ThreadPool;
using cchttp::route::Router;
using cchttp::server::Server;

Server::Server(short port, std::string listen) {
  socket_ = new HttpServerSocket(port, listen);
}
Server::~Server() {
  Stop();
  delete socket_;
  cv_.notify_all();
}

bool Server::Start() {
  if (is_runing_) {
    return is_runing_;
  }

  if (socket_ == nullptr) {
    Logger::GetLogger().Error("[ccHttp] server socket initial failure!");
  }

  bool ret = socket_->Bind() && socket_->Listen();
  if (ret) {
    is_runing_ = true;
    runner_ = std::thread([this]() {
      Run();
      cv_.notify_all();
    });
  }
  return is_runing_;
}

void Server::Stop() {
  if (is_runing_) {
    std::lock_guard<std::mutex> lock(mtx_);
    is_runing_ = false;
  }
  if (runner_.joinable()) {
    runner_.join();
  }
}

void Server::WaitForShutdown() {
  std::unique_lock<std::mutex> lock(mtx_);
  cv_.wait(lock, [this]() { return !is_runing_; });
}

void Server::Run() {
  ThreadPool *thread_pool = ThreadPool::GetInstance();
  while (is_runing_) {
    Router &router = Router::GetInstance();
    auto client = socket_->Accept();
    auto ret = this->socket_->Recv(*client);
    if (ret != nullptr) {
      Logger::GetLogger().Info("[ccHttp] new request - [{}] : {}",
                               ret->Version(), ret->Uri());
      auto handler = router.Find(ret->Method(), ret->Uri());
      handler(*client, *ret);
      delete ret;
    }
    delete client;
  }
}
