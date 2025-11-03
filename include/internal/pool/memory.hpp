#ifndef MEMORY_HPP_
#define MEMORY_HPP_

#include <cstddef>
#include <vector>
namespace cchttp {

namespace pool {

static inline std::size_t AlignUp(std::size_t n, std::size_t align) {
  return (n + align - 1) & ~(align - 1);
}

struct Node {
  Node *next;
};

class FixedSizePool {
public:
  explicit FixedSizePool(std::size_t block_size,
                         std::size_t blocks_per_page = 1024);
  ~FixedSizePool();

  void *Allocate();
  void Dealoocate(void *);

  std::size_t BlockSize() const { return block_size_; }
  std::size_t BlocksPerPage() const { return blocks_per_page_; }

private:
  std::size_t AdjustBlockSize(std::size_t s);
  void Expand();

private:
  std::size_t block_size_;
  std::size_t blocks_per_page_;

  Node *free_list_;
  std::vector<void *> pages_;
};

} // namespace pool

} // namespace cchttp

#endif // !MEMORY_HPP_
