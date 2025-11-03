#include "app/server.hpp"
#include "logger/logger.hpp"
#include "network/network.hpp"
#include "network/response.hpp"
#include "pool/thread.hpp"

#include <mutex>
#include <unordered_map>

using cchttp::log::Logger;
using cchttp::network::HttpServerSocket;
using cchttp::network::packet::HttpRsponse;
using cchttp::pool::ThreadPool;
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
    auto client = socket_->Accept();
    auto ret = this->socket_->Recv(*client);
    if (ret != nullptr) {
      Logger::GetLogger().Info("[ccHttp] new request - [{}] : {}",
                               ret->Version(), ret->Uri());
      delete ret;
      std::unordered_map<std::string, std::string> headers;
      HttpRsponse response(200, "OK", "<h1>Hello ccHttp</h1>", headers);
      client->Send(response.ToString());
    }
    delete client;
  }
}
