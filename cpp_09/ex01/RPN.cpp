#include "RPN.hpp"

bool isValidInput(const std::string& input){

    int operandCount = 0;
    int operatorCount = 0;

    for (size_t i = 0; i < input.length(); ++i) {
        char c = input[i];

        if (c == ' ') {
            continue;
        }

        bool isDigit = std::isdigit(c);
        bool isOperator = (c == '+' || c == '-' || c == '*' || c == '/');

        if (!isDigit && !isOperator) {
            std::cerr << "Error: Forbidden character '" << c << "'" << std::endl;
            return false;
        }
        if(i < (input.length() - 1) && input[i + 1] != ' '){
            std::cerr << "Error: Numbers must be single digits separated by spaces." << std::endl;
            return false;
        }
        if (isDigit) {
            operandCount++;
        } else {
            operatorCount++;
        }

    }
    // A valid RPN expression must have at least one operand, and one more operand (number) than operators.
    if (operandCount == 0 || operandCount != operatorCount + 1) {
        std::cerr << "Error: Unbalanced expression (operators vs operands)." << std::endl;
        return false;
    }
    return true;
}


/*
1.  Scan left to right: It reads input one character at a time and ignores spaces.
2.  Whenever it sees a digit (std::isdigit(c)), it converts the ASCII character to an integer (c - '0') and pushes it onto the rpn stack.
3. 	Whenever it hits an operator: Pop the two elements, execute operation and push back the result
*/

bool calculate(const std::string& input, std::stack<int, std::list<int> >& rpn){

    int result = 0;
    for(size_t i = 0; i < input.length(); ++i){

        char c = input[i];
        if (c == ' ')
			continue;
        
		if(std::isdigit(c))
            rpn.push(c - '0');
        else{
			//Check rpn.size() < 2 so it doesn't pop from an empty/too-small stack.
            if(rpn.size() < 2){
                std::cerr << "Error: Invalid operation order." << std::endl;
                return false;
            }
            int b = rpn.top();
            rpn.pop();
            int a = rpn.top();
            rpn.pop();
            if(c == '+'){
                result = a + b;
            }
            else if(c == '-'){
                result = a - b;
            }
            else if(c == '*'){
                result = a * b;
            }
            else if (c == '/') {
                if (b == 0) {
                    std::cerr << "Error: Division by zero." << std::endl;
                    return false;
                }
                result = a / b;
            }
            rpn.push(result);
        }
    }
	//only one number as result
	if (rpn.size() != 1) {
    	std::cerr << "Error: Invalid expression." << std::endl;
    	return false;
	}
    return true;
}


