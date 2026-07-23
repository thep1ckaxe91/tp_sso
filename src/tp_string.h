#pragma once
#include <cstddef>
#include <cstring>
#include <stdexcept>

namespace tp {

class string {
public:
    string() : m_size(0), m_capacity(15), m_data(new char[16]) {
        m_data[0] = '\0';
    }

    string(const char* str) {
        m_size = std::strlen(str);
        m_capacity = m_size;
        m_data = new char[m_capacity + 1];
        std::memcpy(m_data, str, m_size + 1);
    }

    string(const string& other) {
        m_size = other.m_size;
        m_capacity = other.m_capacity;
        m_data = new char[m_capacity + 1];
        std::memcpy(m_data, other.m_data, m_size + 1);
    }

    string& operator=(const string& other) {
        if (this != &other) {
            delete[] m_data;
            m_size = other.m_size;
            m_capacity = other.m_capacity;
            m_data = new char[m_capacity + 1];
            std::memcpy(m_data, other.m_data, m_size + 1);
        }
        return *this;
    }

    ~string() {
        delete[] m_data;
    }

    const char* c_str() const { return m_data; }
    size_t size() const { return m_size; }
    size_t capacity() const { return m_capacity; }

private:
    size_t m_size;
    size_t m_capacity;
    char* m_data;
};

} // namespace tp
