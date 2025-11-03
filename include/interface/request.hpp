#ifndef REQUEST_HPP_
#define REQUEST_HPP_

#include "packet.hpp"

#include <string>
#include <unordered_map>
namespace cchttp {

namespace network::packet {

enum class RequestMethod {
  kGet,
  kPost,
  kPut,
  kDelete,
};
class HttpRequest : public Packet {
public:
  HttpRequest(const std::string &buffer);
  HttpRequest(const RequestMethod method, const std::string &url);
  ~HttpRequest() = default;

public:
  const std::string &Uri() const { return this->uri_; }
  const RequestMethod Method() const { return this->method_; }
  const std::string &Version() const { return this->version_; }
  const std::string &GetHeader(std::string name) const {
    auto it = headers_.find(name);
    return it->second;
  }
  const std::string &Body() const { return this->body_; }
  const std::string ToString() const;

private:
  std::string uri_;
  RequestMethod method_;
  std::string version_;
  std::unordered_map<std::string, std::string> headers_;
  std::string body_;
};

} // namespace network::packet

} // namespace cchttp
#endif // !REQUEST_HPP_
