#include "RPN.hpp"

int main(int argc, char *argv[]){
    if(argc < 2){
        std::cerr << "Error: not enough arguments" << std::endl;
        return -1;
    }

    if(!isValidInput(argv[1]))
        return -1;
    std::stack<int, std::list<int> > rpn;
    if(!calculate(argv[1], rpn))
        return -1;
    std::cout << rpn.top() << std::endl;
    return 0;
}

/*

Reverse Polish Notation (RPN) is a way of writing math expressions where the operator comes after the numbers—for example, 3 4 + instead of 3 + 4. 
Because operations are evaluated strictly left-to-right using a stack, RPN never needs parentheses or order-of-operations rules.

HP realized that RPN allowed the calculator to evaluate complex math 
using a simple stack with minimal memory.

No "Equal" Key Needed: In RPN, there is no = key. 
Operations happen instantly when you press the operator key, providing immediate feedback and saving keystrokes.  


42			./RPN "7 7 * 7 -"

0 			./RPN "1 2 * 2 / 2 * 2 4 - +"

23  		./RPN "3 4 5 * +"

-3 			./RPN "2 5 -"

2 			./RPN "5 2 /"

42 			./RPN "9 8 * 4 * 4 / 2 + 9 - 8 - 8 - 1 - 6 -"

Invalid Expressions (Should Print Error)

./RPN "(1 + 1)"

./RPN "1 0 /"

./RPN "1 2 3 +"

./RPN "+ 1 2"

./RPN ""

./RPN "   "

./RPN "10 2 +"

./RPN "-1 2 +"


*/