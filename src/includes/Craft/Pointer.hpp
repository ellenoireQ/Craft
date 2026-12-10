#include <memory>
#include <utility>

template <typename T> class Pointer {
public:
  std::unique_ptr<T> x;

  template <typename... Args>
  Pointer(Args &&...args)
      : x(std::make_unique<T>(std::forward<Args>(args)...)) {}

  T &operator*() { return *x; }

  const T &operator*() const { return *x; }

  T *operator->() { return x.get(); }

  const T *operator->() const { return x.get(); }

  bool operator!() const { return !x; }

  explicit operator bool() const { return static_cast<bool>(x); }

  T *get() { return x.get(); }

  const T *get() const { return x.get(); }
};