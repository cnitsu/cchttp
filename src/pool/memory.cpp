#include "pool/memory.hpp"

#include <cstddef>
#include <new>

using cchttp::pool::FixedSizePool;
using cchttp::pool::Node;

FixedSizePool::FixedSizePool(std::size_t block_size,
                             std::size_t blocks_per_page)
    : block_size_(block_size), blocks_per_page_(blocks_per_page),
      free_list_(nullptr) {}

FixedSizePool::~FixedSizePool() {
  for (void *p : pages_) {
    ::operator delete[](p);
  }
}

void *FixedSizePool::Allocate() {
  if (!free_list_) {
    Expand();
  }

  Node *head = free_list_;
  free_list_ = head->next;
  return head;
}

void FixedSizePool::Dealoocate(void *p) {
  if (!p) {
    return;
  }
  Node *node = static_cast<Node *>(p);
  node->next = free_list_;
  free_list_ = node;
}

std::size_t FixedSizePool::AdjustBlockSize(std::size_t s) {
  std::size_t min = sizeof(void *);
  return AlignUp(s < min ? min : s, alignof(void *));
}

void FixedSizePool::Expand() {
  std::size_t page_size = block_size_ * blocks_per_page_;
  char *page = static_cast<char *>(::operator new[](page_size));
  pages_.push_back(page);

  for (std::size_t i = 0; i < blocks_per_page_; i++) {
    char *addr = page + i * block_size_;
    Node *node = reinterpret_cast<Node *>(addr);
    node->next = free_list_;
    free_list_ = node;
  }
}
