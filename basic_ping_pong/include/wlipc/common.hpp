#ifndef WLIPC_COMMON_HPP
#define WLIPC_COMMON_HPP

#include <chrono>
#include <iostream>

void run_experiment(bool& flag, bool desired_value) {
  auto start = std::chrono::high_resolution_clock::now();
  
  size_t cnt = 0;
  while (true) {
    if (flag != desired_value) {
      ++cnt;
      flag = desired_value;
    }

    if (cnt >= 10'000'000) {
      break;
    }
  }

  auto end = std::chrono::high_resolution_clock::now();

  std::cout << std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count() << std::endl;
}

#endif // !WLIPC_COMMON_HPP