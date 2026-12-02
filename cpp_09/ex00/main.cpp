#include "BitcoinExchange.hpp"



int main(int argc, char* argv[]){

    if(argc != 2){
        std::cerr << "Error: Usage \'./name filename\'" << std::endl;
        return 1;
    }
    
    // Create a map to hold the CSV data
    std::map<std::string, double> map_csv;
    if(!getCsvData(map_csv)){
        return 1;
    }

    // Process Input file
    if(!input_file(map_csv, argv[1])){
        return 1;
    }

    /* Test for printing out map_csv
    std::map<std::string, double>::const_iterator it;
    for(it = map_csv.begin(); it != map_csv.end(); ++it){
        // it->first is the Key (Date)
        // it->second is the Value (Decimal)
        std::cout << "Key: " << it->first << " | Value: " << it->second << std::endl;
    
    }
	*/
    
    return 0;
}


void printValue(std::map<std::string, double> map_csv, std::string& date, double factor){  

    double value;
	//cannot use find() cause date might not exist
	//upper_bound(date) returns the first element strictly greater/later (>) than date, not equal to it.
    std::map<std::string, double>::const_iterator it = map_csv.upper_bound(date);

        
    // If the iterator is at the very beginning, it means our input date  is older than the earliest date in our database (e.g., input is 2001, database starts in 2009).
    if (it == map_csv.begin()) {
        std::cerr << "Error: no exchange rate available for date => " << date << std::endl; //though technicallz this will only ever print for 2009-01-01
        return;
    }
    --it; // Move the iterator back to the earlier/correct date. absolutly necesary if date is not in csv file
	
    value = it->second * factor;   
	//std::cout << date << " => " << "Value" << value << std::endl;
    std::cout << date << " => " << factor << " = " << value << std::endl;
}

/*
date | value
2011-01-03 | -3    
2011-01-031| 2
2011-01-03 |11
2011-01-03-| 1.2
2011-0A-09 | 1
22012-01-11| 
2001-42-42  
2009-66-02 | 1
2012-11-31 | 2147483648
*/

/*
GETLINE
 std::getline can only read from streams. 
 It cannot read from a plain string variable.
 std::getline(std::istream& is, std::string& str, char delim)
 
 std::ifstream  inFile;
 inFile.is_open();
 std::string    line;
 std::getline(inFile, line);    //saving one line from inFile; Isolating exactly one row of data at a time

 std::stringstream ss(line);    //Once you have that single line saved in a string, you feed it into a std::stringstream
 std::getline(ss, token, ',');  //feeding line instead of ss is not possible. Must be a stream!

1. std::ofstream (Output File Stream)
    What it's for: Writing into files (creating or overwriting them).
    Analogy: Think of it like std::cout, but instead of printing to the screen, it prints to a file.

2. std::ifstream (Input File Stream)
    What it's for: Reading from files.
    Analogy: Think of it like std::cin, but instead of waiting for keyboard input, it grabs data out of a file.

3. std::fstream (File Stream)
    What it's for: Doing both at the same time.
    Analogy: It can read and write simultaneously, which is handy for editing a file in place, though it requires managing file pointers manually.
*/

/*
The container most suited for a key-value concept in C++ is the Map.

- The Key must be unique!!
- Value is associated to that key, musnt be unique

#include <map>
std::map

E.G.
    std::map<std::string, double> dataMap

    dataMap["2026-07-12"] = 42.5;   // Populating some dummy data for the example

Ordering: Elements are stored in no particular order.


💡💡 How to Search for Elements 💡💡

Common  mistake: Searching for a key using the square brackets like this:
    
    if (dataMap["2026-07-12"] == ... ) {...}
        -> That date doesn't exist in your map, the [] operator will accidentally 
           create it on the spot with a default value of 0.0. 
        -> This bloats your memory and messes up your data.

*/