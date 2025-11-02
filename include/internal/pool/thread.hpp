#ifndef THREAD_HPP_
#define THREAD_HPP_

#include <algorithm>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <functional>
#include <mutex>
#include <queue>
#include <stdexcept>
#include <thread>
#include <utility>
#include <vector>
namespace cchttp {

namespace pool {

class ThreadPool {
private:
  int cnt_core_thread_;
  int cnt_max_thread_;
  int cnt_max_task_;
  int idle_second_;
  int timeout_second_;

  std::function<void(const std::function<void()> &)> reject_policy_;
  std::queue<std::function<void()>> tasks_;
  std::vector<std::thread> workers_;

  bool stop_;
  std::mutex mtx_;
  std::condition_variable cv_;

  static std::atomic<ThreadPool *> instance_;
  static std::mutex check_mtx_;

private:
  ThreadPool(int cnt_core_thread = 8, int cnt_max_thread = 16,
             int cnt_max_task = 160, int idle_second = 5,
             int timeout_second = 10,
             std::function<void(const std::function<void()> &)> reject_policy =
                 nullptr);
  ~ThreadPool();
  ThreadPool(const ThreadPool &) = delete;
  ThreadPool &operator=(const ThreadPool &) = delete;

  template <bool IsCore> auto createNewWorker() {
    return [this]() {
      while (1) {
        std::function<void()> task;
        bool should_exit = false;
        {
          std::unique_lock<std::mutex> lock(mtx_);
          if constexpr (IsCore) {
            cv_.wait(lock, [this]() { return stop_ || !tasks_.empty(); });
          } else {
            auto state =
                cv_.wait_for(lock, std::chrono::seconds(idle_second_),
                             [this]() { return stop_ || !tasks_.empty(); });
            if (!state) {
              should_exit = true;
            }
          }
          if (stop_ && tasks_.empty()) {
            return;
          }
          if (!tasks_.empty()) {
            task = std::move(tasks_.front());
            tasks_.pop();
          }
        }
        if (should_exit && !task) {
          std::unique_lock<std::mutex> lock(mtx_);
          auto current_thread_id = std::this_thread::get_id();
          auto it = std::find_if(workers_.begin(), workers_.end(),
                                 [current_thread_id](const std::thread &t) {
                                   return t.get_id() == current_thread_id;
                                 });
          if (it != workers_.end()) {
            it->detach();
            workers_.erase(it);
          }
          return;
        }
        cv_.notify_one();
        if (task) {
          task();
        }
      }
    };
  };

public:
  static ThreadPool *GetInstance();
  static void Release();
  template <class Func, class... Args> void enqueue(Func &&f, Args &&...args) {
    std::function<void()> task =
        std::bind(std::forward<Func>(f), std::forward<Args>(args)...);
    {
      std::unique_lock<std::mutex> lock(mtx_);
      auto state =
          cv_.wait_for(lock, std::chrono::seconds(timeout_second_), [this]() {
            return stop_ || tasks_.size() < cnt_max_task_;
          });
      if (!state) {
        reject_policy_ ? reject_policy_(task)
                       : throw std::runtime_error(
                             "Task rejected: Too many task is waiting!");
        return;
      }
      if (stop_) {
        return;
      }
      if (!tasks_.empty()) {
        if (workers_.size() < cnt_core_thread_) {
          createNewWorker<true>();
        } else if (workers_.size() < cnt_max_thread_) {
          createNewWorker<false>();
        }
      }
    }
  }
};

} // namespace pool

} // namespace cchttp

#endif // !THREAD_HPP_
