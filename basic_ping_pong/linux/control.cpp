#include <thread>

#include <wlipc/common.hpp>

int main() {
  bool flag;
  std::jthread a([&flag]() { run_experiment(flag, true); });

  run_experiment(flag, false);
}