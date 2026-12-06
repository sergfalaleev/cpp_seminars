/*
Функтор IsCourse, лямбды в sort_priority и filter_min_priority, std::function в apply_filter
Своя команда filter_min_priority k — оставляет заявки с priority>=k.
 */

#include <algorithm>
#include <functional>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct Request {
  int id;
  int course;
  int priority;
};

class IsCourse {
 private:
  int course_;

 public:
  explicit IsCourse(int course) : course_(course) {}
  bool operator()(const Request& r) const { return r.course == course_; }
};

void print_requests(const std::vector<Request>& reqs) {
  if (reqs.empty()) {
    std::cout << "(empty)\n";
    return;
  }
  for (size_t i = 0; i < reqs.size(); i++) {
    if (i != 0) {
      std::cout << " ";
    }
    std::cout << reqs[i].id << ":" << reqs[i].course << ":" << reqs[i].priority;
  }
  std::cout << "\n";
}

void apply_filter(std::vector<Request>& reqs,
                  const std::function<bool(const Request&)>& keep) {
  reqs.erase(std::remove_if(reqs.begin(), reqs.end(),
                            [&keep](const Request& r) { return !keep(r); }),
             reqs.end());
}

int main() {
  std::vector<Request> reqs;

  std::string line;
  while (std::getline(std::cin, line)) {
    std::istringstream in(line);
    std::string cmd;
    in >> cmd;

    if (cmd == "quit") {
      break;

    } else if (cmd == "add") {
      int id, course, priority;
      if (in >> id >> course >> priority) {
        reqs.push_back({id, course, priority});
      } else {
        std::cout << "error\n";
      }

    } else if (cmd == "print") {
      print_requests(reqs);

    } else if (cmd == "filter_course") {
      int c;
      if (!(in >> c)) {
        std::cout << "error\n";
        continue;
      }
      apply_filter(reqs, IsCourse(c));

    } else if (cmd == "sort_priority") {
      std::stable_sort(reqs.begin(), reqs.end(),
                       [](const Request& a, const Request& b) {
                         return a.priority > b.priority;
                       });
    } else if (cmd == "filter_min_priority") {
      int k;
      if (!(in >> k)) {
        std::cout << "error\n";
        continue;
      }
      apply_filter(reqs, [k](const Request& r) { return r.priority >= k; });
    } else {
      std::cout << "error\n";
    }
  }

  return 0;
}
