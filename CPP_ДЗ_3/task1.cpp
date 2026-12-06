/*
Исключения: LabError -> ParseError, RangeError, StateError
Своя команда avg — средний балл по журналу (один знак после запятой), на пустом журнале StateError "journal is empty"
 */

#include <exception>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

class LabError : public std::exception {
 public:
  explicit LabError(std::string message) : msg_(std::move(message)) {}

  const char* what() const noexcept override {
    return (const char*)msg_.c_str();
  }

 private:
  std::string msg_;
};

class ParseError : public LabError {
 public:
  ParseError() : LabError("unknown command") {}
  explicit ParseError(const std::string& message) : LabError(message) {}
};
class RangeError : public LabError {
 public:
  RangeError() : LabError("score out of range") {}
};

class StateError : public LabError {
 public:
  StateError() : LabError("nothing to undo") {}
  explicit StateError(const std::string& message) : LabError(message) {}
};

struct Entry {
  int id;
  int score;
  Entry(int id, int score) : id(id), score(score) {}
};

class Journal {
 public:
  void add(int id, int score) {
    if (score < 0 or score > 10) {
      throw RangeError();
    } else {
      entries_.push_back(Entry(id, score));
    }
  }

  void undo() {
    if (entries_.empty()) {
      throw StateError();
    } else {
      entries_.pop_back();
    }
  }

  void list() const {
    if (entries_.empty()) {
      std::cout << "(empty)\n";
      return;
    }
    for (size_t i = 0; i < entries_.size(); i++) {
      if (i > 0) {
        std::cout << " ";
      }
      std::cout << entries_[i].id << ":" << entries_[i].score;
    }
    std::cout << "\n";
  }

  double average() const {
    if (entries_.empty()) {
      throw StateError("journal is empty");
    }
    int sum = 0;
    int len = entries_.size();
    for (int i = 0; i < len; i++) {
      sum += entries_[i].score;
    }
    return 1.0 * sum / len;
  }

 private:
  std::vector<Entry> entries_;
};

int read_int(std::istringstream& in) {
  int x;
  if (!(in >> x)) {
    throw ParseError("missing argument");
  }
  return x;
}

bool execute(Journal& journal, const std::string& line) {
  std::istringstream in(line);
  std::string cmd;
  in >> cmd;

  if (cmd == "stop") {
    return false;
  } else if (cmd == "add") {
    int id = read_int(in);
    int score = read_int(in);
    journal.add(id, score);
  } else if (cmd == "undo") {
    journal.undo();
  } else if (cmd == "list") {
    journal.list();
  } else if (cmd == "avg") {
    std::cout << std::fixed << std::setprecision(1) << journal.average()
              << "\n";
  } else {
    throw ParseError();
  }

  return true;
}

int main() {
  Journal journal;
  std::string line;

  while (std::getline(std::cin, line)) {
    try {
      if (!execute(journal, line)) {
        break;
      }
    } catch (const LabError& e) {
      std::cout << "error: " << e.what() << "\n";
    }
  }

  return 0;
}
