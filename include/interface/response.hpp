#ifndef RESPONSE_HPP_
#define RESPONSE_HPP_

#include "packet.hpp"

#include <string>
#include <unordered_map>

namespace cchttp {

namespace network::packet {

class HttpResponse : public Packet {
public:
  // for client construct a packet;
  HttpResponse(const std::string &response);
  // for server construct a response;
  HttpResponse(const int &status, const std::string &msg,
               const std::string &body,
               const std::unordered_map<std::string, std::string> &headers);
  ~HttpResponse() = default;

  const std::string &GetHeader(std::string name) const {
    auto it = headers_.find(name);
    return it->second;
  }
  const std::string &Body() const { return this->body_; }
  const std::string ToString() const;

private:
  std::string version_;
  int status_code_;
  std::string status_message_;
  std::unordered_map<std::string, std::string> headers_;
  std::string body_;
};

} // namespace network::packet

} // namespace cchttp

#endif // !RESPONSE_HPP_
