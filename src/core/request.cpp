#include "request.hpp"

#include <sstream>

using cchttp::network::packet::HttpRequest;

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
HttpRequest::HttpRequest(const RequestMethod method, const std::string &url) {
  this->method_ = method;

  // Parse URL to extract URI if it's a full URL
  std::string uri = url;
  if (url.find("http://") == 0 || url.find("https://") == 0) {
    // Find the start of the path
    std::size_t scheme_end = url.find("://");
    if (scheme_end != std::string::npos) {
      std::size_t host_start = scheme_end + 3;
      std::size_t path_start = url.find("/", host_start);

      if (path_start != std::string::npos) {
        uri = url.substr(path_start);
        // Extract host for default header
        std::string host = url.substr(host_start, path_start - host_start);
        this->headers_["Host"] = host;
      } else {
        uri = "/";
        // Extract host for default header
        std::string host = url.substr(host_start);
        this->headers_["Host"] = host;
      }
    }
  }

  this->uri_ = uri;
  this->version_ = "HTTP/1.1";

  // Set default headers if not already set
  if (this->headers_.find("Host") == this->headers_.end()) {
    this->headers_["Host"] = "localhost";
  }
  this->headers_["Connection"] = "close";
  this->headers_["User-Agent"] = "cchttp/1.0";

  // Set Content-Type for POST and PUT requests
  if (method == RequestMethod::kPost || method == RequestMethod::kPut) {
    this->headers_["Content-Type"] = "application/x-www-form-urlencoded";
  }
}

const std::string HttpRequest::ToString() const {
  std::string result;

  // Add request line
  switch (method_) {
  case RequestMethod::kGet:
    result += "GET ";
    break;
  case RequestMethod::kPost:
    result += "POST ";
    break;
  case RequestMethod::kPut:
    result += "PUT ";
    break;
  case RequestMethod::kDelete:
    result += "DELETE ";
    break;
  }

  result += uri_ + " " + version_ + "\r\n";

  // Add headers
  for (const auto &header : headers_) {
    result += header.first + ": " + header.second + "\r\n";
  }

  // Add empty line
  result += "\r\n";

  // Add body if present
  if (!body_.empty()) {
    result += body_;
  }

  return result;
}
