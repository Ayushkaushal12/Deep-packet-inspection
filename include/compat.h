#ifndef DPI_COMPAT_H
#define DPI_COMPAT_H

#include <stdexcept>
#include <utility>


namespace DPI {

// Very basic std::optional replacement for compilers without C++17 support
// (like GCC 6.3.0)
template <typename T> class Optional {
public:
  Optional() : has_value_(false) {}
  Optional(const T &value) : has_value_(true), value_(value) {}
  Optional(T &&value) : has_value_(true), value_(std::move(value)) {}
  Optional(const Optional &other)
      : has_value_(other.has_value_), value_(other.value_) {}
  Optional(Optional &&other) noexcept
      : has_value_(other.has_value_), value_(std::move(other.value_)) {
    other.has_value_ = false;
  }

  static Optional<T> none() { return Optional(); }

  Optional &operator=(const Optional &other) {
    if (this != &other) {
      has_value_ = other.has_value_;
      if (has_value_)
        value_ = other.value_;
    }
    return *this;
  }

  Optional &operator=(Optional &&other) noexcept {
    if (this != &other) {
      has_value_ = other.has_value_;
      if (has_value_)
        value_ = std::move(other.value_);
      other.has_value_ = false;
    }
    return *this;
  }

  bool has_value() const { return has_value_; }
  explicit operator bool() const { return has_value_; }

  const T &value() const {
    if (!has_value_)
      throw std::runtime_error("Optional has no value");
    return value_;
  }

  T &value() {
    if (!has_value_)
      throw std::runtime_error("Optional has no value");
    return value_;
  }

  const T &operator*() const { return value_; }
  T &operator*() { return value_; }

  const T *operator->() const { return &value_; }
  T *operator->() { return &value_; }

  T value_or(const T &default_value) const {
    return has_value_ ? value_ : default_value;
  }

private:
  bool has_value_;
  T value_;
};

// Simple constant to represent nothing
struct NullOpt {};
static const NullOpt NullOptional = {};

template <typename T> inline bool operator==(const Optional<T> &opt, NullOpt) {
  return !opt.has_value();
}
template <typename T> inline bool operator==(NullOpt, const Optional<T> &opt) {
  return !opt.has_value();
}
template <typename T> inline bool operator!=(const Optional<T> &opt, NullOpt) {
  return opt.has_value();
}
template <typename T> inline bool operator!=(NullOpt, const Optional<T> &opt) {
  return opt.has_value();
}

} // namespace DPI

#endif // DPI_COMPAT_H
