#pragma once
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <stdexcept>

namespace tp {

class string {
public:
  string();
  string(const char *c_str);
  string(const string &other);
  string &operator=(const string &other);
  ~string();

  const char *c_str() const;
  size_t size() const;
  size_t capacity() const;
  char *data();
  const char *data() const;

private:
  struct str_impl {
    char *m_data;
    std::size_t m_capacity;
    std::size_t m_size;

    str_impl();
    str_impl(const char *c_str);
    str_impl(const str_impl &other);
    str_impl &operator=(const str_impl &other);
    char *data();
    const char *data() const;
    ~str_impl();
  };
  struct sso_impl {
    char m_data[23];
    uint8_t m_size;

    sso_impl();
    sso_impl(const char *c_str);
    sso_impl(const sso_impl &other);
    sso_impl &operator=(const sso_impl &other);
    char *data();
    const char *data() const;
  };

  union {
    str_impl str;
    sso_impl sso;
  };
};

} // namespace tp
