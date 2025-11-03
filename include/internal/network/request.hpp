#ifndef REQUEST_HPP_
#define REQUEST_HPP_

#include "network/packet.hpp"
#include "route/router.hpp"

#include <string>
#include <unordered_map>
namespace cchttp {

namespace network::packet {

class HttpRequest : public Packet {
public:
  HttpRequest(const std::string &buffer);
  ~HttpRequest() = default;

public:
  const std::string &Uri() const { return this->uri_; }
  const cchttp::route::RequestMethod Method() const { return this->method_; }
  const std::string &Version() const { return this->version_; }
  const std::string &GetHeader(std::string name) const {
    auto it = headers_.find(name);
    return it->second;
  }
  const std::string &Body() const { return this->body_; }

private:
  std::string uri_;
  cchttp::route::RequestMethod method_;
  std::string version_;
  std::unordered_map<std::string, std::string> headers_;
  std::string body_;
};

} // namespace network::packet

} // namespace cchttp
#endif // !REQUEST_HPP_
