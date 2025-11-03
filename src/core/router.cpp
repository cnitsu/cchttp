#include "router.hpp"
#include "network.hpp"
#include "request.hpp"
#include "response.hpp"

using cchttp::network::packet::RequestMethod;
using cchttp::route::handler;
using cchttp::route::Router;

Router &Router::GetInstance() {
  static Router router;
  return router;
}

void Router::Get(const std::string &uri, const handler &handle) {
  this->Use(RequestMethod::kGet, uri, handle);
}
void Router::Post(const std::string &uri, const handler &handle) {
  this->Use(RequestMethod::kPost, uri, handle);
}
void Router::Put(const std::string &uri, const handler &handle) {
  this->Use(RequestMethod::kPut, uri, handle);
}
void Router::Delete(const std::string &uri, const handler &handle) {
  this->Use(RequestMethod::kDelete, uri, handle);
}

handler &Router::Find(RequestMethod method, const std::string &uri) {
  static handler deafult_handler = [](const network::Socket &client,
                                      const network::packet::HttpRequest &) {
    std::unordered_map<std::string, std::string> headers;
    network::packet::HttpResponse response(
        404, "404 Not Found", "<center><h1>404 Not Found</h1></center>",
        headers);
    client.Send(response.ToString());
  };

  auto find_in_map = [&](auto &map) -> handler & {
    auto it = map.find(uri);
    if (it != map.end()) {
      return it->second;
    }
    return deafult_handler;
  };

  switch (method) {
  case RequestMethod::kGet:
    return find_in_map(method_get_);
  case RequestMethod::kPost:
    return find_in_map(method_post_);
  case RequestMethod::kPut:
    return find_in_map(method_put_);
  case RequestMethod::kDelete:
    return find_in_map(method_delete_);
  default:
    return deafult_handler;
  }
}
