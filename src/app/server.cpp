#include "app/server.hpp"
#include "logger/logger.hpp"
#include "network/network.hpp"
#include "pool/thread.hpp"

#include <mutex>

using cchttp::log::Logger;
using cchttp::network::TcpSocket;
using cchttp::pool::ThreadPool;
using cchttp::server::Server;

Server::Server(short port, std::string listen) {
  socket_ = new TcpSocket(port, listen);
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
    auto client = socket_->Accept();
    this->socket_->Recv(*client);
    client->Send("<h1>Hello ccHttp</h1>");
    delete client;
  }
}
