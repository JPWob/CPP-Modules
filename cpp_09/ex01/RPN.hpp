#include <iostream>
#include <stack>
#include <string>
#include <list>


bool isValidInput(const std::string& input);
bool calculate(const std::string& input, std::stack<int, std::list<int> >& rpn);