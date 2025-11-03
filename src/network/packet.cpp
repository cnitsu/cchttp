#include "network/packet.hpp"

#include <cstddef>
#include <string>

using cchttp::network::packet::Packet;

std::size_t cchttp::network::packet::FindCRLF(const char *buffer,
                                              const std::size_t &len) {
  for (int i = 0; i < len; i++) {
    if (buffer[i] == '\r' && buffer[i + 1] == '\n') {
      return i;
    }
  }
  return std::string::npos;
}
