#include "network/response.hpp"

#include <sstream>
#include <string>
#include <unordered_map>

using cchttp::network::packet::HttpRsponse;

HttpRsponse::HttpRsponse(const std::string &response) {
  auto char_array = response.c_str();
  std::size_t buffer_len = response.size();
  std::size_t idx = FindCRLF(char_array, buffer_len);

  // Parse status line
  if (idx != std::string::npos) {
    std::string line(char_array, char_array + idx);
    std::istringstream iss(line);
    std::string version;
    int status_code;
    iss >> version >> status_code;

    this->version_ = version;
    this->status_code_ = status_code;

    // Get status message (rest of the line)
    std::getline(iss >> std::ws, this->status_message_);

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

HttpRsponse::HttpRsponse(
    const int &status, const std::string &msg, const std::string &body,
    const std::unordered_map<std::string, std::string> &headers) {

  // Set basic response information
  this->status_code_ = status;
  this->status_message_ = msg;
  this->body_ = body;
  this->version_ = "HTTP/1.1";

  // Copy provided headers
  this->headers_ = headers;

  // Set necessary default headers if not provided
  if (this->headers_.find("Content-Length") == this->headers_.end()) {
    this->headers_["Content-Length"] = std::to_string(body.length());
  }

  if (this->headers_.find("Content-Type") == this->headers_.end()) {
    this->headers_["Content-Type"] = "text/html; charset=utf-8";
  }

  if (this->headers_.find("Server") == this->headers_.end()) {
    this->headers_["Server"] = "cchttp/1.0";
  }

  if (this->headers_.find("Connection") == this->headers_.end()) {
    this->headers_["Connection"] = "close";
  }
}

const std::string HttpRsponse::ToString() const {
  std::string msg;

  // Build status line
  msg += version_ + " " + std::to_string(status_code_) + " " + status_message_ +
         "\r\n";

  // Build headers
  for (const auto &header : headers_) {
    msg += header.first + ": " + header.second + "\r\n";
  }

  // Add empty line between headers and body
  msg += "\r\n";

  // Add body if exists
  if (!body_.empty()) {
    msg += body_;
  }

  return msg;
}
