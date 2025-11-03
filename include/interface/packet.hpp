#ifndef PACKET_HPP_
#define PACKET_HPP_

#include <cstddef>
namespace cchttp {

namespace network::packet {

std::size_t FindCRLF(const char *buffer, const std::size_t &len);

class Packet {
public:
  explicit Packet() = default;
  virtual ~Packet() = default;
};

} // namespace network::packet

} // namespace cchttp

#endif // !PACKET_HPP_
