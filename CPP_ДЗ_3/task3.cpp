/*
copy-and-swap — в operator=(const Draft&)
move-and-swap — в operator=(Draft&&)

move a a: содержимое остаётся прежним - tmp забирает буфер, swap возвращает его обратно. После обычного move источник пустой
 */

#include <algorithm>
#include <cstddef>
#include <cstring>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <utility>

class Draft {
 private:
  void grow(std::size_t min_cap) {
    std::size_t new_cap = std::max(capacity_ * 2, min_cap);
    char* new_data = new char[new_cap];
    if (size_ > 0) {
      std::memcpy(new_data, data_, size_);
    }
    delete[] data_;
    data_ = new_data;
    capacity_ = new_cap;
  }

  char* data_ = nullptr;
  std::size_t size_ = 0;
  std::size_t capacity_ = 0;

 public:
  Draft() = default;

  Draft(const Draft& other) {
    if (other.size_ == 0) {
      return;
    }
    data_ = new char[other.size_];
    std::memcpy(data_, other.data_, other.size_);
    size_ = capacity_ = other.size_;
  }

  Draft(Draft&& other) noexcept
      : data_(std::exchange(other.data_, nullptr)),
        size_(std::exchange(other.size_, 0)),
        capacity_(std::exchange(other.capacity_, 0)) {}

  Draft& operator=(const Draft& other) {
    Draft tmp(other);
    swap(*this, tmp);
    return *this;
  }

  Draft& operator=(Draft&& other) noexcept {
    Draft tmp(std::move(other));
    swap(*this, tmp);
    return *this;
  }

  friend void swap(Draft& a, Draft& b) noexcept {
    std::swap(a.data_, b.data_);
    std::swap(a.size_, b.size_);
    std::swap(a.capacity_, b.capacity_);
  }

  void append(const char* s) {
    std::size_t len = std::strlen(s);
    if (len == 0) {
      return;
    }
    if (size_ + len > capacity_) {
      grow(size_ + len);
    }
    std::memcpy(data_ + size_, s, len);
    size_ += len;
  }

  void append(const std::string& s) { append(s.c_str()); }

  void clear() { size_ = 0; }

  friend std::ostream& operator<<(std::ostream& os, const Draft& d) {
    if (d.size_ == 0) {
      os << "(empty)";
    } else {
      os.write(d.data_, d.size_);
    }
    return os;
  }

  ~Draft() { delete[] data_; }
};

int main() {
  std::map<std::string, Draft> drafts;

  auto find_draft = [&drafts](const std::string& name) -> Draft* {
    auto it = drafts.find(name);
    return it == drafts.end() ? nullptr : &it->second;
  };

  std::string line;
  while (std::getline(std::cin, line)) {
    std::istringstream in(line);
    std::string cmd;
    in >> cmd;

    if (cmd == "quit") {
      break;

    } else if (cmd == "new") {
      std::string name;
      if (!(in >> name)) {
        std::cout << "error\n";
        continue;
      }
      drafts[name] = Draft{};

    } else if (cmd == "append") {
      std::string name, text;
      if (!(in >> name >> text)) {
        std::cout << "error\n";
        continue;
      }
      Draft* d = find_draft(name);
      if (d == nullptr) {
        std::cout << "error\n";
        continue;
      }
      d->append(text);

    } else if (cmd == "copy" || cmd == "move") {
      std::string dst_name, src_name;
      if (!(in >> dst_name >> src_name)) {
        std::cout << "error\n";
        continue;
      }
      Draft* dst = find_draft(dst_name);
      Draft* src = find_draft(src_name);
      if (dst == nullptr || src == nullptr) {
        std::cout << "error\n";
        continue;
      }
      if (cmd == "copy") {
        *dst = *src;
      } else {
        *dst = std::move(*src);
      }

    } else if (cmd == "show") {
      std::string name;
      if (!(in >> name)) {
        std::cout << "error\n";
        continue;
      }
      Draft* d = find_draft(name);
      if (d == nullptr) {
        std::cout << "error\n";
        continue;
      }
      std::cout << *d << "\n";

    } else {
      std::cout << "error\n";
    }
  }

  return 0;
}
