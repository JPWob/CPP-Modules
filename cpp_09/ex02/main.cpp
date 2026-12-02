#include "PmergeMe.hpp"

size_t  ItemVector::comparisons = 0;
size_t  ItemDeque::comparisons = 0;

int main(int argc, char **argv){

    if(argc < 2){
        std::cerr << "Error: No arguments" << std::endl;
        return 1;
    }
	
	
	std::vector<ItemVector>   vec_initial_chain;
	vec_initial_chain.reserve(argc - 1);

	std::deque<ItemDeque>     deq_initial_chain;
	

	// Parse ARGV into a vetor of ints
	std::vector<unsigned int> raw;
	raw.reserve(argc - 1);
	try {

		for (int i = 1; i < argc; ++i) {
            raw.push_back(parse_positive_int(argv[i]));
        }

		// Print Before:
        std::cout << "Before:";
        for (size_t i = 0; i < raw.size(); ++i) {
            std::cout << " " << raw[i];
        }
        std::cout << std::endl;
	}
	catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
        return 1;
    }

	//Fill & Sort Vector with indexed Item
	double vec_start = get_time_us();
    for (int i = 0; i < argc -1; ++i) {
        vec_initial_chain.push_back(ItemVector(raw[i], i));
    }
	std::vector<ItemVector> sorted_vector = sort_vector(vec_initial_chain, argc);
	double vec_time = get_time_us() - vec_start;


	//Fill & Sort Deque with indexed Item
	double deq_start = get_time_us();
    for (int i = 0; i < argc -1; ++i) {
        deq_initial_chain.push_back(ItemDeque(raw[i], i));
    }
    std::deque<ItemDeque> sorted_deque = sort_deque(deq_initial_chain, argc);
	double deq_time = get_time_us() - deq_start;


    // Print After
    std::cout << "After:";
    for (size_t i = 0; i < sorted_vector.size(); ++i) {
        std::cout << " " << sorted_vector[i].value;
        if(sorted_vector[i].value != sorted_deque[i].value) {
            std::cerr << "\nError: Mismatch between vector and deque results at index " << i << std::endl;
            return 1;
        }
    }
    std::cout << std::endl;

    // Print Timings
    std::cout << std::fixed << std::setprecision(5);
    std::cout << "Time to process a range of " << sorted_vector.size()
              << " elements with std::vector : " << vec_time << " us" << std::endl;
    std::cout << "Time to process a range of " << sorted_deque.size()
              << " elements with std::deque  : " << deq_time << " us" << std::endl;

    //std::cout << "Number of comparisons Vector: " << ItemVector::comparisons << std::endl;
    //std::cout << "Number of comparisons Deque: " << ItemDeque::comparisons << std::endl;
}

