#include "pool/thread.hpp"
#include <atomic>
#include <functional>
#include <mutex>

using cchttp::pool::ThreadPool;

// initial static member
std::atomic<ThreadPool *> ThreadPool::instance_(nullptr);
std::mutex ThreadPool::check_mtx_;

ThreadPool::ThreadPool(
    int cnt_core_thread, int cnt_max_thread, int cnt_max_task, int idle_second,
    int timeout_second,
    std::function<void(const std::function<void()> &)> reject_policy)
    : cnt_core_thread_(cnt_core_thread), cnt_max_thread_(cnt_max_thread),
      cnt_max_task_(cnt_max_task), idle_second_(cnt_max_thread),
      reject_policy_(reject_policy), stop_(false) {}

ThreadPool::~ThreadPool() {
  {
    std::unique_lock<std::mutex> lock(mtx_);
    stop_ = true;
  }
  cv_.notify_all();
  for (auto it = workers_.begin(); it != workers_.end();
       it = workers_.erase(it)) {
    if (it->joinable()) {
      it->join();
    }
  }
}

ThreadPool *ThreadPool::GetInstance() {
  ThreadPool *tmp = instance_.load(std::memory_order_acquire);
  if (!tmp) {
    std::lock_guard<std::mutex> lock(check_mtx_);
    tmp = instance_.load(std::memory_order_relaxed);
    if (!tmp) {
      tmp = new ThreadPool;
      instance_.store(tmp, std::memory_order_release);
    }
  }
  return tmp;
}

void ThreadPool::Release() {
  ThreadPool *tmp = instance_.load(std::memory_order_acquire);
  if (tmp) {
    std::lock_guard<std::mutex> lock(check_mtx_);
    tmp = instance_.load(std::memory_order_relaxed);
    if (tmp) {
      delete tmp;
      instance_.store(nullptr, std::memory_order_release);
    }
  }
}
