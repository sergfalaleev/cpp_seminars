/*
Ресурс это слот принтера, состояние: acquired_ и active_count_.
Своё - rename(new_name) меняет имя без освобождения
RAII при исключении: released выводится раньше error, а значит деструктор сработал при раскрутке стека; после catch — free
 */

#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>

class PrinterGuard {
 private:
  void release() noexcept {
    if (!acquired_) return;
    acquired_ = false;
    active_count_--;
    std::cout << "released " << name_ << "\n";
  }

  std::string name_;
  bool acquired_ = false;
  static inline int active_count_ = 0;

 public:
  explicit PrinterGuard(std::string name) : name_(std::move(name)) {
    acquired_ = true;
    active_count_++;
    std::cout << "acquired " << name_ << "\n";
  }

  PrinterGuard(const PrinterGuard&) = delete;
  PrinterGuard& operator=(const PrinterGuard&) = delete;

  void use() const {
    if (acquired_) std::cout << "using " << name_ << "\n";
  }

  void rename(std::string new_name) {
    std::cout << "renamed " << name_ << " -> " << new_name << "\n";
    name_ = std::move(new_name);
  }

  static int active_count() { return active_count_; }

  ~PrinterGuard() { release(); }
};

void report_state() {
  if (PrinterGuard::active_count() == 0)
    std::cout << "free\n";
  else
    std::cout << "busy:" << PrinterGuard::active_count() << "\n";
}

int main() {
  {
    PrinterGuard guard("lab-printer");
    guard.use();
  }
  report_state();

  try {
    {
      PrinterGuard guard("lab-printer");
      throw std::runtime_error("simulated failure");
    }
  } catch (const std::exception& e) {
    std::cout << "error: " << e.what() << "\n";
  }
  report_state();
  {
    PrinterGuard guard("lab-printer");
    guard.rename("lab-printer-2");
    guard.use();
  }
  report_state();

  return 0;
}
