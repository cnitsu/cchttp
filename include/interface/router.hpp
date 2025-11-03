#ifndef ROUTER_HPP_
#define ROUTER_HPP_

#include "network.hpp"
#include "request.hpp"
#include <functional>
#include <string>
namespace cchttp {

namespace route {
using handler = std::function<void(const network::Socket &,
                                   const network::packet::HttpRequest &)>;

class Router {
public:
  explicit Router() = default;
  ~Router() = default;
  static Router &GetInstance();

  Router(const Router &) = delete;
  Router &operator=(const Router &) = delete;
  Router(Router &&) = default;
  Router &operator=(Router &&) = default;

private:
  void Use(network::packet::RequestMethod method, const std::string &uri,
           const handler &handle) {
    // TODO fatal for duplicated uri key.
    switch (method) {
    case network::packet::RequestMethod::kGet:
      method_get_[uri] = handle;
      break;
    case network::packet::RequestMethod::kPost:
      method_post_[uri] = handle;
      break;
    case network::packet::RequestMethod::kPut:
      method_put_[uri] = handle;
      break;
    case network::packet::RequestMethod::kDelete:
      method_delete_[uri] = handle;
      break;
      // TODO warn msg for default;
    }
  }

public:
  void Get(const std::string &uri, const handler &handle);
  void Post(const std::string &uri, const handler &handle);
  void Put(const std::string &uri, const handler &handle);
  void Delete(const std::string &uri, const handler &handle);
  handler &Find(network::packet::RequestMethod method, const std::string &uri);

private:
  // std::unordered_map<std::string, handler> route_map_;
  std::unordered_map<std::string, handler> method_get_;
  std::unordered_map<std::string, handler> method_post_;
  std::unordered_map<std::string, handler> method_put_;
  std::unordered_map<std::string, handler> method_delete_;
};

} // namespace route

} // namespace cchttp

#endif // !ROUTER_HPP_
