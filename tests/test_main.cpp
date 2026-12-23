#include "test_harness.hpp"

#include <iostream>

int main() {
  const auto& tests = nexus::test::Registry();
  int passed = 0;
  int failed = 0;

  for (const auto& tc : tests) {
    try {
      tc.fn();
      std::cout << "[PASS] " << tc.name << '\n';
      ++passed;
    } catch (const std::exception& ex) {
      std::cerr << "[FAIL] " << tc.name << " -> " << ex.what() << '\n';
      ++failed;
    } catch (...) {
      std::cerr << "[FAIL] " << tc.name << " -> unknown exception\n";
      ++failed;
    }
  }

  std::cout << "\nSummary: " << passed << " passed, " << failed << " failed (total "
            << tests.size() << ")\n";
  return failed == 0 ? 0 : 1;
}
