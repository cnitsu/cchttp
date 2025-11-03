#include "network/request.hpp"
#include "route/router.hpp"

#include <sstream>

using cchttp::network::packet::HttpRequest;
using cchttp::route::RequestMethod;

HttpRequest::HttpRequest(const std::string &buffer) {
  auto char_array = buffer.c_str();
  std::size_t buffer_len = buffer.size();
  std::size_t idx = FindCRLF(char_array, buffer_len);

  // Parse request line
  if (idx != std::string::npos) {
    std::string line(char_array, char_array + idx);
    std::istringstream iss(line);
    std::string method;
    iss >> method >> this->uri_ >> this->version_;

    if ("GET" == method) {
      this->method_ = RequestMethod::kGet;
    } else if ("POST" == method) {
      this->method_ = RequestMethod::kPost;
    } else if ("PUT" == method) {
      this->method_ = RequestMethod::kPut;
    } else if ("DELETE" == method) {
      this->method_ = RequestMethod::kDelete;
    }
    char_array += (idx + 2);
    buffer_len -= (idx + 2);
  }

  // Parse headers
  while ((idx = FindCRLF(char_array, buffer_len)) != std::string::npos &&
         idx > 0) {
    std::string header_line(char_array, char_array + idx);
    std::size_t colon_pos = header_line.find(':');
    if (colon_pos != std::string::npos) {
      std::string key = header_line.substr(0, colon_pos);
      std::string value = header_line.substr(colon_pos + 1);

      // Trim whitespace
      key.erase(0, key.find_first_not_of(" \t"));
      key.erase(key.find_last_not_of(" \t") + 1);
      value.erase(0, value.find_first_not_of(" \t"));
      value.erase(value.find_last_not_of(" \t") + 1);

      this->headers_[key] = value;
    }
    char_array += (idx + 2);
    buffer_len -= (idx + 2);
  }

  // Check for empty line indicating end of headers
  if (idx == 0 && buffer_len >= 2) {
    char_array += 2; // Skip the empty line (CRLF)
    buffer_len -= 2;

    // Parse body if there's remaining data
    if (buffer_len > 0) {
      this->body_ = std::string(char_array, buffer_len);
    }
  }
}
