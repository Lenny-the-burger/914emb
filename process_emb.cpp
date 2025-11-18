#include <iostream>
#include <cstring>
#include <fstream>
#include <sstream>
#include <string>

#define WORD_LENGTH 20
// how big is vocab (use wc -l on embedding file to find out)
#define ALLOC_SIZE 1089770

#define VEC_SIZE 50

// Process txt embedding file into two binary files

using namespace std;

int main(int argc, char* argv[]) {
	if (argc < 2) {
		cerr << "Usage: " << argv[0] << " <input_file>" << endl;
		return 1;
	}

	string input_filename = argv[1];
	cout << "Processing embedding file: " << input_filename << endl;

	int max_word_length = 20;
	if (argc >= 3) {
		max_word_length = stoi(argv[2]);
	}

	string output_vecs_filename = input_filename + "_vec.bin";
	string output_words_filename = input_filename + "_words.txt";

	ofstream vecs_out(output_vecs_filename, ios::binary);
	ofstream words_out(output_words_filename, ios::binary);

	if (!vecs_out.is_open() || !words_out.is_open()) {
		cerr << "Error opening output files." << endl;
		return 1;
	}

	ifstream input_file(input_filename);
	if (!input_file.is_open()) {
		cerr << "Error opening input file: " << input_filename << endl;
		return 1;
	}

	string line;
	float* vec[VEC_SIZE];
	char word_buffer[WORD_LENGTH + 2] = { 0 }; // +2 for null terminator and newline

	int word_count = 0;

	// Write to the output streams while reading
	// each word gets 20 chars + null terminator + newline
	// if word is shorter than 20 chars, pad with nulls
	while (getline(input_file, line)) {
		istringstream iss(line);
		string word;
		iss >> word;
		// Copy word to buffer and pad with nulls if necessary
		strncpy_s(word_buffer, word.c_str(), max_word_length);
		for (size_t i = word.length(); i < max_word_length; ++i) {
			word_buffer[i] = '\0';
		}
		word_buffer[max_word_length] = '\n'; // newline at the end
		// Write word to words file
		words_out.write(word_buffer, max_word_length + 1);
		// Read vector components
		float vec[VEC_SIZE];
		for (int i = 0; i < VEC_SIZE; ++i) {
			if (!(iss >> vec[i])) {
				cerr << "Error reading vector component for word: " << word << endl;
				return -1;
			}
		}

		// Write vector to binary file
		vecs_out.write(reinterpret_cast<char*>(vec), sizeof(float) * VEC_SIZE);
		word_count++;
		if (word_count % 100000 == 0) {
			cout << "Processed " << word_count << " words." << endl;
		}
	}

	input_file.close();
	vecs_out.close();
	words_out.close();
	cout << "Processing complete. Total words processed: " << word_count << endl;
	return 0;
}