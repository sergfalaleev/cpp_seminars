/*
concept Printable: тип можно вывести через os << x, наложен на оба параметра Pair, operator== дополнительно требует equality_comparable
Своё: метод swap_parts() возвращает Pair<Second, First>, команда swap room i печатает пару в обратном порядке
 */

#include <concepts>
#include <cstddef>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

template <typename T>
concept Printable = requires(std::ostream& os, const T& x) {
  { os << x } -> std::same_as<std::ostream&>;
};

template <Printable First, Printable Second>
class Pair {
 public:
  First first;
  Second second;

  Pair(First first, Second second)
      : first(std::move(first)), second(std::move(second)) {}

  bool operator==(const Pair& other) const
    requires std::equality_comparable<First> and
             std::equality_comparable<Second>
  {
    return (first == other.first and second == other.second);
  }

  friend std::ostream& operator<<(std::ostream& os, const Pair& p) {
    os << "(" << p.first << ", " << p.second << ")";
    return os;
  }

  Pair<Second, First> swap_parts() const {
    return Pair<Second, First>(second, first);
  }
};

template <typename First, typename Second>
void print_log(const std::vector<Pair<First, Second>>& log) {
  if (log.empty()) {
    std::cout << "(empty)\n";
    return;
  }
  for (std::size_t i = 0; i < log.size(); i++) {
    if (i > 0) {
      std::cout << " ";
    }
    std::cout << log[i];
  }
  std::cout << "\n";
}

template <typename First, typename Second>
bool valid_index(const std::vector<Pair<First, Second>>& log, long long i) {
  long long len = log.size();
  return (0 <= i and i < len);
}

template <typename First, typename Second>
void eq_log(const std::vector<Pair<First, Second>>& log, long i, long j) {
  if (!valid_index(log, i) or !valid_index(log, j)) {
    std::cout << "error\n";
    return;
  }
  if (log[i] == log[j]) {
    std::cout << "equal\n";
  } else {
    std::cout << "not equal\n";
  }
}

int main() {
  std::vector<Pair<std::string, int>> room;    // студент -> аудитория
  std::vector<Pair<int, std::string>> course;  // номер пары -> предмет

  std::string line;
  while (std::getline(std::cin, line)) {
    std::istringstream in(line);
    std::string cmd;
    std::string log_name;
    in >> cmd;

    if (cmd == "quit") {
      break;

    } else if (cmd == "put" and (in >> log_name)) {
      if (log_name == "room") {
        std::string name;
        int aud;
        if (in >> name >> aud) {
          room.push_back(Pair<std::string, int>(name, aud));
        } else {
          std::cout << "error\n";
        }
      } else if (log_name == "course") {
        int slot;
        std::string title;
        if (in >> slot >> title) {
          course.push_back(Pair<int, std::string>(slot, title));
        } else {
          std::cout << "error\n";
        }
      } else {
        std::cout << "error\n";
      }

    } else if (cmd == "print" and (in >> log_name)) {
      if (log_name == "room") {
        print_log(room);
      } else if (log_name == "course") {
        print_log(course);
      } else {
        std::cout << "error\n";
      }

    } else if (cmd == "find" and (in >> log_name)) {
      if (log_name == "room") {
        std::string name;
        if (!(in >> name)) {
          std::cout << "error\n";
          continue;
        }
        bool found = false;
        for (size_t i = 0; i < room.size(); i++) {
          if (room[i].first == name) {
            std::cout << room[i] << "\n";
            found = true;
            break;
          }
        }
        if (!found) {
          std::cout << "error\n";
        }
      } else if (log_name == "course") {
        int slot;
        if (!(in >> slot)) {
          std::cout << "error\n";
          continue;
        }
        bool found = false;
        for (size_t i = 0; i < course.size(); i++) {
          if (course[i].first == slot) {
            std::cout << course[i] << "\n";
            found = true;
            break;
          }
        }
        if (!found) {
          std::cout << "error\n";
        }
      } else {
        std::cout << "error\n";
      }

    } else if (cmd == "eq" and (in >> log_name)) {
      long i, j;
      if (!(in >> i >> j)) {
        std::cout << "error\n";
      } else if (log_name == "room") {
        eq_log(room, i, j);
      } else if (log_name == "course") {
        eq_log(course, i, j);
      } else {
        std::cout << "error\n";
      }

    } else if (cmd == "swap" and (in >> log_name)) {
      long i;
      if (!(in >> i)) {
        std::cout << "error\n";
      } else if (log_name == "room" and valid_index(room, i)) {
        std::cout << room[i].swap_parts() << "\n";
      } else if (log_name == "course" and valid_index(course, i)) {
        std::cout << course[i].swap_parts() << "\n";
      } else {
        std::cout << "error\n";
      }

    } else {
      std::cout << "error\n";
    }
  }

  return 0;
}
