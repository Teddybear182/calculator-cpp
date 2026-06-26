#include <string>
#include <vector>
#include <numbers>

#include "token.h"

class Tokenizer {
private:
  static Token read_num(const std::string& source, size_t& index);
  static Token read_op(const std::string& source, size_t& index);
  static std::string read_int(const std::string& source, size_t& index);
  static bool is_operator(char ch);
  
public: 
  static std::vector<Token> tokenize(const std::string input);
}; 