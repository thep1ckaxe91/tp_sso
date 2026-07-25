#include "tp_string.h"

namespace tp {
/*
The question of implementing the sso remains:
how do we know when to/how to switch from sso to normal heap alloc?

comments:
- we should only switch from sso -> heap, this is one way only
- we should able to identify the current state of the class, sso/heap
- invalid state is:
  + size is larger than capacity
  + m_data[size] != '\0'
  + 

*/
constexpr float GF = 1.5f;

string::string() {

}
string::string(const char* c_str){}
string::string(const string& other){}
string& string::operator=(const string& other){}
string::~string(){}

const char* string::c_str() const{}
size_t string::size() const{}
size_t string::capacity() const{}
char * string::data(){}
const char * string::data() const{}

string::str_impl::str_impl(){}
string::str_impl::str_impl(const char* c_str){}
string::str_impl::str_impl(const str_impl& other){}
string::str_impl& string::str_impl::operator=(const str_impl& other){}
char * string::str_impl::data(){}
const char * string::str_impl::data() const{}

string::str_impl::~str_impl(){}
string::sso_impl::sso_impl(){}
string::sso_impl::sso_impl(const char* c_str){}
string::sso_impl::sso_impl(const sso_impl& other){}
string::sso_impl& string::sso_impl::operator=(const sso_impl& other){}
char * string::sso_impl::data(){}
const char * string::sso_impl::data() const{}

}