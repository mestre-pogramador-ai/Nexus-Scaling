#pragma once

#include <cmath>
#include <functional>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace nexus::test {

struct TestCase {
  std::string name;
  std::function<void()> fn;
};

inline std::vector<TestCase>& Registry() {
  static std::vector<TestCase> cases;
  return cases;
}

inline int RegisterTest(std::string name, std::function<void()> fn) {
  Registry().push_back(TestCase{std::move(name), std::move(fn)});
  return 0;
}

class AssertionFailure : public std::runtime_error {
 public:
  using std::runtime_error::runtime_error;
};

inline void ExpectTrue(bool cond, const char* expr, const char* file, int line) {
  if (!cond) {
    std::ostringstream oss;
    oss << file << ":" << line << " assertion failed: " << expr;
    throw AssertionFailure(oss.str());
  }
}

inline void ExpectNear(double a, double b, double eps, const char* file, int line) {
  if (std::fabs(a - b) > eps) {
    std::ostringstream oss;
    oss << file << ":" << line << " expected " << a << " ~= " << b << " (eps=" << eps << ")";
    throw AssertionFailure(oss.str());
  }
}

}  // namespace nexus::test

#define NEXUS_TEST(name)                                                       \
  static void TestFn_##name();                                                 \
  static const int kReg_##name = ::nexus::test::RegisterTest(#name, TestFn_##name); \
  static void TestFn_##name()

#define EXPECT_TRUE(cond) ::nexus::test::ExpectTrue((cond), #cond, __FILE__, __LINE__)
#define EXPECT_FALSE(cond) ::nexus::test::ExpectTrue(!(cond), "!(" #cond ")", __FILE__, __LINE__)
#define EXPECT_EQ(a, b) ::nexus::test::ExpectTrue(((a) == (b)), #a " == " #b, __FILE__, __LINE__)
#define EXPECT_NEAR(a, b, eps) ::nexus::test::ExpectNear((a), (b), (eps), __FILE__, __LINE__)
